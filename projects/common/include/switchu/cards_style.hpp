#pragma once

#include <cstdint>

namespace cards {

inline constexpr int kP5RStyle = 4; // Keep the saved value used by earlier builds.
inline constexpr int kP4GStyle = 5;
inline constexpr int kP3REStyle = 6;
inline constexpr int kStyleCount = kP3REStyle - kP5RStyle + 1;

struct PersonaStyle {
    const char* name;
    const char* shortName;
    std::uint32_t surface, accent, panel, muted, text;
};

inline constexpr PersonaStyle kPersonaStyles[kStyleCount] = {
    {"Persona 5 Royal", "P5R", 0x0d0d0dff, 0xd92323ff, 0x732424ff, 0x7b7b7bff, 0xffffffff},
    {"Persona 4 Golden", "P4G", 0x23212aff, 0xffd51bff, 0x404052ff, 0xe3dedbff, 0xfffcf0ff},
    {"Persona 3 Reload", "P3R", 0x071438ff, 0x36dcffff, 0x173b87ff, 0xaacfffff, 0xf0fbffff},
};

constexpr int normalizeStyle(std::int64_t style) {
    return style >= kP5RStyle && style <= kP3REStyle ? static_cast<int>(style) : kP5RStyle;
}

constexpr const PersonaStyle& personaStyle(int style) {
    return kPersonaStyles[normalizeStyle(style) - kP5RStyle];
}

} // namespace cards
