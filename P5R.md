# P5R — Persona 5 Royal theme

A single custom look for the CardsNX home menu, redrawn after *Persona 5 Royal*: crimson and ink,
cut plates instead of rounded glass, a poster for the selected game and a compact cover strip.
It replaces the original Default / Material 3 / Soft / Snow styles — P5R is always on.

![The main screen](docs/p5r/preview.png)

## Palette

| Colour | Hex | Where |
|---|---|---|
| Ink | `#0d0d0d` | plates, shadows, the dark half of the backdrop |
| Red | `#d92323` | the backdrop, accents, the focused plate's backing |
| Burgundy | `#732424` | the raster dots, tiles, the music card |
| Gray | `#7b7b7b` | secondary text, empty tiles |
| Paper | `#ffffff` | headline strips, icons, the active button |

## What changed

**The home screen** (`projects/cards/src/CardsActivity.cpp`)

- `drawCrimsonBackdrop`: the angular red/ink composition with the burgundy dot raster.
- `drawCrimsonPanel`: the section badge, the game's poster (with a diagonal sweep when it changes),
  the title split into one or two slanted paper strips in Rubik Black Italic, and four actions
  (Play / Options / Grid / the pinned panel app).
- `drawCrimsonCards`: the cover rail at the bottom, the chosen card outlined in red.
- The focused plate (top bar buttons and the actions) now sways gently — `drawCrimsonButtonPlate`
  shifts the face and the backing by ±1.5–3 px and tilts them ±2.5°. Turned off by
  *Settings → Look → Animations*.
- Every other screen keeps the same language: settings, quick settings, music, playlist,
  notifications, news, the game grid and folders, power, trophies, the lock screen, toasts.

**Smooth diagonal edges** (`lib/nxui/src/core/ConvexFill.hpp`, `Renderer::drawConvexPolygon`)

The old renderer only had axis-aligned rectangles and circles, so slanted edges were stepped.
`drawConvexPolygon` fills a convex polygon with an anti-aliased coverage ramp along every edge.

**Type** — `projects/cards/romfs/fonts/Rubik-BlackItalic.ttf` (SIL OFL 1.1, see
`OFL-Rubik.txt`), used for the game title, the section headings and the Play button.

**Nintendo page** — nine icons in the same style (`projects/cards/romfs/icons/p5r_*.png`):
News, eShop, Album, Controllers, Mii, Friends, Browser, Nintendo Switch Online, Settings.
`Library::systemIconPath` prefers them when they are there.

**Sound** — three menu cues in `projects/cards/romfs/sfx/`: `navigation.wav` (moving between
rows), `enter.wav` (**A**), `back.wav` (**B**). `Audio::play` maps the old cue names onto them.

**Music** — `Audio` scans `romfs:/music` first and keeps the SD folder as a fallback. The release
bundle carries four tracks in `switch/CardsNX/cards/music/`.

**No style picker** — `Settings` no longer stores `style`, `companion.hpp` pins the knob to
`cards::kP5RStyle`, and NXToggle keeps only the Layout buttons. The saved value stays `4`, so an
older `settings.json` keeps working.

**The theme's constants** live in `projects/common/include/switchu/cards_style.hpp`.

## Building

Upstream's build works as before (`xmake`, devkitPro):

```bash
xmake f -p cross -m release -a aarch64 --toolchain=devkita64 --homebrew=y
xmake build CardsNX        # the hbmenu version
xmake build HomeNX         # the HOME replacement
```

The P5R bundle itself was built with devkitA64 straight from the sources plus the release
`CardsNX-full-v2.2.zip` for the launcher and the exefs; see `xmake.lua` for the romfs rules
(fonts, icons, `sfx`, `music`).

## Installing

See the `README-P5R.txt` inside the release archive: copy `atmosphere`, `config` and `switch` to
the microSD root, boot the emuMMC profile. **NXToggle → Disable** brings the system menu back.

## Credits

- [CardsNX](https://github.com/ad3333m/CardsNX) by ad3333m (GPLv3) — the base.
- [Rubik](https://github.com/googlefonts/rubik) by Hubert & Fischer (SIL OFL 1.1).
- Persona 5 Royal is a trademark of Atlus; this is a fan-made look-alike, no assets are copied.
