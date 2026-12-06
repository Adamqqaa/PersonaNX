# P5R — Persona 5 Royal for Nintendo Switch

A home menu replacement in the style of Persona 5 Royal, built on [CardsNX](https://github.com/ad3333m/CardsNX).

![P5R on a Switch](docs/p5r/screenshot.jpg)

## English

### What you need

- A Nintendo Switch with Atmosphère (UltraNX or any build that boots an emuMMC profile).
- A microSD card, 150 MB free.
- A PC to copy the files.

### Install

1. Power the console off completely (hold the power button, don't use sleep).
2. Take the microSD out and connect it to your PC.
3. Download `P5R-HOME.zip` from [Releases](https://github.com/Adamqqaa/PersonaNX/releases) and open it.
4. Copy the three folders from the archive — `atmosphere`, `config` and `switch` — to the root of the card.
   If the card already has a `switch/CardsNX` folder from an older P5R build, remove it first.
5. Put the card back and boot the console. Start your usual emuMMC profile.

The menu opens by itself at boot. Press **HOME** in a game to come back to it.

### Sound and music

- Menu sounds: **Settings → Sound**.
- Background music: the **note** icon on the home screen.

### Rollback to the stock menu

- **NXToggle → Disable**, then reboot. `Enable` turns P5R on again.
- Or, with the console off, move `atmosphere/contents/0100000000001000` from the card to your PC.

### If you get a black screen

1. Hold the power button for about 12 seconds to turn the console off.
2. Remove the microSD and move `atmosphere/contents/0100000000001000` to your PC.
3. Boot the console — the stock menu comes back.

---

## Русский

### Что нужно

- Nintendo Switch с Atmosphère (UltraNX или любая сборка, которая запускает профиль emuMMC).
- microSD, свободно 150 МБ.
- Компьютер, чтобы скопировать файлы.

### Установка

1. Полностью выключи консоль (зажми кнопку питания, не сон).
2. Достань microSD и подключи её к компьютеру.
3. Скачай `P5R-HOME.zip` из [релизов](https://github.com/Adamqqaa/PersonaNX/releases) и открой архив.
4. Скопируй три папки из архива — `atmosphere`, `config` и `switch` — в корень карты.
   Если на карте уже есть папка `switch/CardsNX` от старой сборки P5R, сначала удали её.
5. Вставь карту обратно и включи консоль. Запусти свой обычный профиль emuMMC.

Меню откроется само при загрузке. Из игры возвращает кнопка **HOME**.

### Звук и музыка

- Звуки меню: **Настройки → Звук**.
- Фоновая музыка: значок **ноты** на главном экране.

### Возврат к штатному меню

- **NXToggle → Disable**, затем перезагрузка. `Enable` снова включает P5R.
- Или при выключенной консоли перенеси `atmosphere/contents/0100000000001000` с карты на компьютер.

### Если чёрный экран

1. Зажми кнопку питания примерно на 12 секунд, чтобы выключить консоль.
2. Достань microSD и перенеси `atmosphere/contents/0100000000001000` на компьютер.
3. Включи консоль — вернётся штатное меню.

---

Persona 5 Royal is a trademark of Atlus. This is a fan-made look-alike: no game assets are included.
CardsNX is licensed under GPL-3.0.


