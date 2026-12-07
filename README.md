# PersonaNX for Nintendo Switch

![Persona 5 Royal on a Switch](docs/p5r/screenshot.jpg)

![Persona 4 Golden on a Switch](docs/p5r/persona-4-golden.jpg)

![Persona 3 Reload on a Switch](docs/p5r/persona-3-reload.jpg)

## HB Menu

Download [PersonaNX.nro](https://github.com/Adamqqaa/PersonaNX/releases/download/v2.2-preview5/PersonaNX.nro), copy it to `/switch/PersonaNX.nro` on your microSD, and open it from HB Menu.

Скачай [PersonaNX.nro](https://github.com/Adamqqaa/PersonaNX/releases/download/v2.2-preview5/PersonaNX.nro), скопируй в `/switch/PersonaNX.nro` на microSD и запусти через HB Menu.

Choose a theme in **Settings → Look → Styles**. Для смены темы открой **Настройки → Вид → Стили**.

The sections below cover the system HOME package. Разделы ниже относятся к пакету для замены системного HOME.

## English

### What you need

- A Nintendo Switch with Atmosphère (UltraNX or any build that boots an emuMMC profile).
- 150 MB free on the microSD.
- [`PersonaNX-HOME.zip`](https://github.com/Adamqqaa/PersonaNX/releases/download/v2.2-preview5/PersonaNX-HOME.zip).
- A PC. A USB-C cable, or Wi-Fi, or a card reader — any one of them.

### Install — pick any of the three ways

**A. Over USB from the console (MTP). Nothing to take apart.**

1. Boot the console and press **HOME**.
2. Open **Settings → Console → Connect to a computer**.
3. Plug the Switch into the PC with a USB-C cable that carries data.
4. The console shows up on the PC as **Switch → SD Card**.
5. Copy `atmosphere`, `config` and `switch` from the archive into the card root.
   If there is a `switch/CardsNX` from an older P5R build, delete that folder first.
6. Reboot the console.

**B. Over Wi-Fi (FTP).**

1. Launch any FTP server on the console — `ftpd` or `sys-ftpd` from hbmenu.
2. Connect from the PC (FileZilla, WinSCP, Explorer): `ftp://<console IP>`, port `5000`, no login.
3. Copy the same three folders into the card root, replacing what is there.
4. Reboot the console.

**C. With a card reader. The console stays off.**

1. Power the console off completely (hold the power button — not sleep).
2. Take the microSD out and connect it to the PC.
3. Copy the three folders into the card root.
4. Put the card back and boot.

### After installing

A reboot is needed with any of the three ways: the menu is loaded once, at boot.
In a game, **HOME** brings it back. Choose a theme in **Settings → Look → Styles**.

### Upgrading from an older P5R build

Delete `switch/CardsNX` before copying, then copy everything as usual.
Over MTP: right-click → Delete. Over FTP: delete the folder. Card reader: on the PC.

### Rollback to the stock menu

- **NXToggle → Disable**, then reboot. `Enable` turns P5R on again.
- Or, with the console off, move `atmosphere/contents/0100000000001000` from the card to the PC.

### If you get a black screen

1. Hold the power button for about 12 seconds to turn the console off.
2. Remove the microSD and move `atmosphere/contents/0100000000001000` to the PC.
3. Boot the console — the stock menu comes back.

---

## Русский

### Что нужно

- Nintendo Switch с Atmosphère (UltraNX или любая сборка, которая запускает профиль emuMMC).
- 150 МБ свободного места на microSD.
- [`PersonaNX-HOME.zip`](https://github.com/Adamqqaa/PersonaNX/releases/download/v2.2-preview5/PersonaNX-HOME.zip).
- Компьютер. Кабель USB-C, или Wi-Fi, или картридер — что-то одно.

### Установка — выбери любой из трёх способов

**A. По USB прямо с консоли (MTP). Разбирать ничего не нужно.**

1. Включи консоль и нажми **HOME**.
2. Открой **Настройки → Консоль → Connect to a computer**.
3. Подключи Switch к компьютеру кабелем USB-C, который передаёт данные.
4. На компьютере консоль появится как **Switch → SD Card**.
5. Скопируй `atmosphere`, `config` и `switch` из архива в корень карты.
   Если там уже есть `switch/CardsNX` от старой сборки P5R, сначала удали эту папку.
6. Перезагрузи консоль.

**B. По Wi-Fi (FTP).**

1. Запусти на консоли любой FTP-сервер — `ftpd` или `sys-ftpd` из hbmenu.
2. Подключись с компьютера (FileZilla, WinSCP, проводник): `ftp://<IP консоли>`, порт `5000`, без логина.
3. Скопируй те же три папки в корень карты с заменой файлов.
4. Перезагрузи консоль.

**C. Через картридер. Консоль выключена.**

1. Полностью выключи консоль (зажми кнопку питания — не сон).
2. Достань microSD и подключи её к компьютеру.
3. Скопируй три папки в корень карты.
4. Вставь карту обратно и включи консоль.

### После установки

Перезагрузка нужна при любом способе: меню загружается один раз, при старте.
Из игры возвращает кнопка **HOME**. Тема меняется в **Настройки → Вид → Стили**.

### Обновление поверх старой сборки P5R

Перед копированием удали `switch/CardsNX`, дальше как обычно.
По MTP: правая кнопка → Удалить. По FTP: удалить папку. Через картридер: на компьютере.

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
