# KeyWizard

A HID built for Waveshare ESP32S3 3.5 Devboard with many features

Key Functionality:
- HID for any OS (Mouse, Keyboard, Media Control)
- NVS based encrypted password and favourites manager
- Dedicated CLI over Serial USB for managing NVS content
- SD card dependent script and clipboard typing
- MP3 Player (live streams over wifi)
- Wifi Manager custom (Remote HID Interface, Wifi config, OTA,..)

In Detail description:

#Main Screen
<img width="480" height="320" alt="Screen1" src="docs/Screen1.png" />
- The icon bar at the bottom shows every feature as a symbol button in two rows of 7 tiles. Top row: Power Off, Passkeys, Login data, Install, Keyboard, Mouse, Shortcuts. Bottom row: Scripts, Favourites, MP3 Player, OTA. The remaining tiles are free for future features.
- The icons are generated with `tools/gen_home_icons.py` (Pillow), which writes the `src/ui_img_*_s_png.c` files.
- The OTA button activates the WifiManager Portal with many features such as Remote Interface and OTA, it requires the 6-PIN code in the Passkey window.
- The Power Off button turns the board off using the internal PMU. It can be turned on again with the power button on the board or by connecting USB-C.
- The percentage refers to the level of the attached battery or says "USB-C" without one.
- A label on the left upper side appears in case of Wifi connectivity with alternating clock+date and ip address.
- The KeyWizard logo is also a button that activates config mode to enter the CLI via Serial Monitor (Baudrate 115200).

#Mouse
<img width="480" height="320" alt="Screen10" src="https://github.com/user-attachments/assets/f1870fed-1923-4ec3-a13e-3eef5540471e" />
- Space as mousepad.
- Buttons on either side for respective mouse click.
- Middle button for repeated left-click. Activates once pressed for a while and deactivates on first touch.

#Keyboard
<img width="480" height="320" alt="Screen2" src="https://github.com/user-attachments/assets/f5e93c26-8f25-4df0-896b-f5f0f4c79f46" />
- Usual LVGL keyboard with custom font to fit board.
- ENTER send text to the host.
- Plus button adds content of box to clipboard (saved on SD card).
- Right arrow leads to the clipboard window (up next).
- Shortcuts symbol to go to Shortcuts window.

#Clipboard
<img width="480" height="320" alt="Screen8" src="https://github.com/user-attachments/assets/cfd201e6-ae5e-437a-82ef-5c988d04f5f6" />
- Scroll through Clipboard elements.
- Print button prints element to host.
- Enter button triggers enter key on host.
- Del button deletes selected element.
- WoL button uses content of element as a MAC address to send a magic packet over local network.
- Shortcuts symbol to go to Shortcuts window.

#Shortcuts
<img width="480" height="320" alt="Screen3" src="https://github.com/user-attachments/assets/8803b924-3a5a-4fc1-af09-8232b2ceaed0" />
- Many known keyboard shortcuts to trigger respectivly on host.
- Some of them support repeated triggering while pressing.
- Menus for Win, Ctrl combis as well as Fx buttons.
- Some media buttons that usually work on most systems.

#Passkeys (Password Manager)
<img width="480" height="320" alt="Screen5" src="docs/Screen5.png" />
- Allows entering a configured 6-digit-pin (via CLI).
- The key and lock symbols at the bottom show the state: the lock is closed while the stored data is locked and opens once it has been unlocked with the pin.
- Scroll to choose saved encrypted password strings (element in NVS consists of KEY and STRING/VALUE, KEY is visible in list to choose from, VALUE could be username\tpassword).
- Pressing the Enter button triggers the decryption, which takes (for one time) about 20-30 seconds, and then prints VALUE to host.

#Login Data
<img width="480" height="320" alt="Screen11" src="docs/Screen11.png" />
- Same layout and same 6-digit-pin as Passkeys (a pin entered on one of the two screens also counts for the other).
- The small upper body symbol marks the screen, the lock next to it is open while the stored data is unlocked and closed while it is locked.
- Every entry consists of a KEY (shown in the list), a user and a password, stored encrypted in its own NVS namespace.
- Pressing the Enter button types: user, TAB, password, ENTER, e.g. for a Windows sign-in. User and password are typed exactly as stored.
- Entries are managed with the desktop client (buttons "Add Login" / "Remove Login", KeyWizard has to be unlocked) or via CLI:
  - `set login [KEY] [USER] [PASSWORD]`, a user with spaces in quotes: `set login office-pc "Max Muster" secret`
  - `get login [KEY]`, `remove login [KEY]`
  - KEY: max. 15 characters, no spaces. The password is the rest of the line.
- `change-pin` re-encrypts the login data as well, `remove all` deletes it.

#Install (winget)
<img width="480" height="320" alt="Screen12" src="docs/Screen12.png" />
- Installs programs with winget in an administrator command prompt.
- Repositories are plain text files (not encrypted) in the root of the SD card whose name starts with `winget`, e.g. `winget_basics.txt`, `winget_office.txt`. The list on the left shows them alphabetically without prefix and extension.
- One winget package id per line, optionally followed by extra winget arguments (e.g. `VideoLAN.VLC --scope machine`). Empty lines and lines starting with `#` are ignored. Example: [docs/examples/winget_basics.txt](docs/examples/winget_basics.txt)
- Selecting a repository shows its programs with a checkbox each, all ticked at the start. The two symbol buttons tick / untick all, the counter shows ticked/total.
- The install button first asks for the account that answers the UAC prompt:

  <img width="480" height="320" alt="Screen12_account" src="docs/Screen12_account.png" />

  - `Current user`: the signed-in user is an administrator, the UAC prompt is confirmed with Left+Enter.
  - A login data entry (see Login Data): for a standard user, the UAC prompt asks for admin credentials. The entry is decrypted (pin needed if still locked, same pin as Passkeys/Login Data, the lock shows the state) and typed into the prompt.
  - The checkbox with the upper body symbol: ticked = the prompt has user name and password fields (user, TAB, password, ENTER, e.g. domain PCs), unticked = the admin account is preselected and only the password is typed (typical home PC with one local admin).
- Then an admin cmd is opened (Win+R, `cmd`, Ctrl+Shift+Enter, UAC) and one command line is typed:
  `for %p in (ID1 ID2 ...) do winget install --id %p -e -h --accept-package-agreements --accept-source-agreements`, programs with extra arguments get their own `winget install` call.

#Scripts
<img width="480" height="320" alt="Screen6" src="https://github.com/user-attachments/assets/71f260c0-6e67-4e89-bac3-457bfaf7b2ee" />
- Scroll through filenames of txt files saved on SD card under /scripts.
- Enter button prints content of txt file (without considerate pauses, line after line) after triggering cmd via Win+R.
- Enabling powershell checkbox replaces cmd as an argument in Win+R with powershell.

#Favourites
<img width="480" height="320" alt="Screen7" src="https://github.com/user-attachments/assets/1d66baad-fa88-4060-93cd-b093cfa63130" />
- Favourites are also dependent on the 6-digit-pin entered in passkeys and require decryption.
- They work in the same princible as passkeys (also configurable via CLI).
- Enter prints VALUE of selected element.
- Checking Win+R makes the Enter button print VALUE into Win+R box which is helpful in opening links in system browser for example.

#MP3 Player
<img width="480" height="320" alt="Screen4" src="https://github.com/user-attachments/assets/7e061a57-b7a7-4938-b1fe-8f6d922102a4" />
- Scrolling through mp3 files from /music on SD card.
- At the begin of the list appear the elements of the urls.txt file in /music (for http streams, format: NAME|LINK\n, requires Wifi connectivity).
- Usual Control buttons. Rapid clicking might crash the board.
- Info of track or stream shown as much as possible.
- Automatic shuffle after track ends.
- Indicator is able of seeking but not very flexible or reliable.

#Black Screen
<img width="480" height="320" alt="Screen9" src="https://github.com/user-attachments/assets/f6bfd5b9-5326-4ae6-8417-8c699a1853c1" />
- After a timeout, the screen goes black to save the screen and power.
- If shook lightly or touched, the screen lights up again, but shows this screen first to avoid accidental touching.
- Slider unlocks to Main Screen.
- MP3 Player info shown at the buttom if active.
- Clock is shown in the left lower corner if Wifi is active.
- Battery percentage is shown in the right lower corner.
- Clicking on the KeyWizard Symbol tells the time via audio in English.
- If entered through KeyWizard symbol on Main Screen, this screen isn't escapable without reboot.

More details and info to follow...
Use the release files to flash the complete system (BIN file) to Waveshare 3.5inch Devboard.
(functional without SD card, SD card should be in FAT32)
