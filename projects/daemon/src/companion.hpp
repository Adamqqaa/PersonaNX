#pragma once
// The companion web app (homenx.pages.dev/app): this Switch's side. With CardsNX's Settings >
// Internet > Companion app on (config/SwitchU/companion.json: {"enabled":true,"key":"<32 hex>"}),
// it stays connected to the relay (the homenx-companion worker, in the room the key names) and sends
// what's playing, the battery and today's play time; the web app's {"cmd":"games"} gets the list of
// software (from HomeNX's icon cache). It uses the Discord status's network pieces (presence.hpp):
// the newlib heap, the small WebSocket client, the shared network start.
#include "presence.hpp"

#include <switchu/control_cache.hpp>

#include <filesystem>

namespace switchu::daemon::companion {
namespace detail {
using namespace switchu::daemon::presence::detail;

inline constexpr const char* kRelayHost = "homenx-companion.4demsher.workers.dev";
inline Thread g_thread;
inline std::atomic<bool> g_run{false};
inline bool g_started = false;

struct Cfg {
    bool enabled = false;
    std::string key;
};

inline Cfg readCfg() {
    Cfg c;
    try {
        std::ifstream f("sdmc:/config/SwitchU/companion.json");
        if (!f) return c;
        const auto j = nlohmann::json::parse(f, nullptr, false);
        if (!j.is_object()) return c;
        c.enabled = j.contains("enabled") && j["enabled"].is_boolean() && j["enabled"].get<bool>();
        if (j.contains("key") && j["key"].is_string()) c.key = j["key"].get<std::string>();
        bool hex = c.key.size() == 32;
        for (char ch : c.key) hex = hex && ((ch >= '0' && ch <= '9') || (ch >= 'a' && ch <= 'f'));
        if (!hex) c.enabled = false;
    } catch (...) {
        c.enabled = false;
    }
    return c;
}

inline std::string hex16(u64 v) {
    char buf[17];
    std::snprintf(buf, sizeof(buf), "%016lX", static_cast<unsigned long>(v));
    return buf;
}

// The software on this Switch, by name: HomeNX's icon cache knows every title it has seen.
inline std::string gamesJson() {
    std::string out = "{\"type\":\"games\",\"games\":[";
    bool first = true;
    std::error_code ec;
    for (const auto& e : std::filesystem::directory_iterator(switchu::control_cache::kCacheDir, ec)) {
        const std::string file = e.path().filename().string();
        if (file.size() != 21 || file.compare(16, 5, ".meta") != 0) continue;
        const u64 tid = std::strtoull(file.substr(0, 16).c_str(), nullptr, 16);
        switchu::control_cache::Meta meta;
        if (!tid || !switchu::control_cache::readMeta(tid, meta)) continue;
        const char* name = meta.name[0] ? meta.name : meta.english_name;
        if (!name[0]) continue;
        out += std::string(first ? "" : ",") + "{\"tid\":\"" + hex16(tid) + "\",\"name\":" + jsonText(name) + "}";
        first = false;
    }
    return out + "]}";
}

// Today's date where the Switch is (for "played today").
inline int today() {
    TimeCalendarTime t{};
    TimeCalendarAdditionalInfo info{};
    if (R_FAILED(timeToCalendarTimeWithMyRule(static_cast<u64>(std::time(nullptr)), &t, &info))) return 0;
    return t.year * 10000 + t.month * 100 + t.day;
}

inline void threadFunc(void*) {
    Gateway gw;
    Cfg cfg;
    bool pmUp = false;
    u64 cfgAt = 0, retryAt = 0, stateAt = 0, sentAt = 0, lastTick = 0, playedMs = 0;
    u64 seenTid = 0, hbAt = 0;
    long long sinceMs = 0;
    int failures = 0, day = 0;
    std::string lastSent, name, hbPath;
    std::vector<std::string> msgs;
    auto now = []() { return armTicksToNs(armGetSystemTick()) / 1'000'000ULL; };
    while (g_run.load()) {
        try {
            const u64 t = now();
            if (t >= cfgAt) {
                cfg = readCfg();
                cfgAt = t + 10000;
            }
            if (!cfg.enabled) {
                if (gw.isOpen()) gw.close();
                svcSleepThread(1'000'000'000ULL);
                continue;
            }
            if (!pmUp) pmUp = R_SUCCEEDED(pmdmntInitialize()) && R_SUCCEEDED(pminfoInitialize());
            if (!ensureNet()) {
                svcSleepThread(5'000'000'000ULL);
                continue;
            }
            if (!gw.isOpen()) {
                if (t < retryAt) {
                    svcSleepThread(500'000'000ULL);
                    continue;
                }
                if (!gw.open(kRelayHost, "/switch?key=" + cfg.key)) {
                    ++failures;
                    retryAt = t + std::min<u64>(60000, 5000ULL * static_cast<u64>(failures));
                    continue;
                }
                failures = 0;
                lastSent.clear();
            }
            // Played today: counted here while software runs (since the Switch started).
            const u64 tid = pmUp ? runningGame() : 0;
            if (lastTick && tid) playedMs += std::min<u64>(t - lastTick, 5000);
            lastTick = t;
            if (const int d = today(); d && d != day) {
                day = d;
                playedMs = 0;
            }
            if (tid != seenTid) {
                seenTid = tid;
                sinceMs = static_cast<long long>(std::time(nullptr)) * 1000;
                name = tid ? gameName(tid) : std::string();
                hbPath.clear();
                hbAt = 0;
            }
            if (tid && t >= hbAt) { // homebrew: the .nro by its own name
                hbAt = t + 3000;
                const std::string nro = homebrewNow(sinceMs / 1000);
                if (nro != hbPath) {
                    hbPath = nro;
                    name = nro.empty() ? gameName(tid) : nroName(nro);
                }
            }
            if (t >= stateAt) {
                stateAt = t + 2000;
                u32 battery = 0;
                PsmChargerType charger = PsmChargerType_Unconnected;
                psmGetBatteryChargePercentage(&battery);
                psmGetChargerType(&charger);
                std::string playing = "null";
                if (tid)
                    playing = "{\"name\":" + jsonText(name.empty() ? std::string("a game") : name)
                            + (hbPath.empty() ? ",\"tid\":\"" + hex16(tid & ~0xFFFULL) + "\"" : std::string())
                            + ",\"since\":" + std::to_string(sinceMs) + "}";
                const std::string state = "{\"type\":\"state\",\"playing\":" + playing + ",\"battery\":" + std::to_string(battery)
                                        + ",\"charging\":" + (charger != PsmChargerType_Unconnected ? "true" : "false")
                                        + ",\"todayMinutes\":" + std::to_string(playedMs / 60000) + "}";
                // Sent when it changes, and every 25 s anyway (it keeps the connection alive).
                if (state != lastSent || t - sentAt > 25000) {
                    gw.sendText(state);
                    lastSent = state;
                    sentAt = t;
                }
            }
            msgs.clear();
            if (!gw.poll(msgs)) {
                ++failures;
                retryAt = now() + std::min<u64>(60000, 5000ULL * static_cast<u64>(failures));
                continue;
            }
            for (const std::string& m : msgs)
                if (m.find("\"cmd\":\"games\"") != std::string::npos) gw.sendText(gamesJson());
            svcSleepThread(200'000'000ULL);
        } catch (...) {
            gw.close();
            retryAt = now() + 30000;
            svcSleepThread(1'000'000'000ULL);
        }
    }
    gw.close();
    if (pmUp) {
        pminfoExit();
        pmdmntExit();
    }
}

} // namespace detail

inline void start() {
    if (detail::g_started) return;
    detail::g_run.store(true);
    static void* stack = _memalign_r(_REENT, 0x1000, 0x40000); // (newlib's heap, as the Discord status's)
    if (stack && R_SUCCEEDED(threadCreate(&detail::g_thread, detail::threadFunc, nullptr, stack, 0x40000, 0x3F, -2))
        && R_SUCCEEDED(threadStart(&detail::g_thread))) {
        detail::g_started = true;
    }
}

inline void stop() {
    if (!detail::g_started) return;
    detail::g_run.store(false);
    threadWaitForExit(&detail::g_thread);
    threadClose(&detail::g_thread);
    detail::g_started = false;
}

} // namespace switchu::daemon::companion
