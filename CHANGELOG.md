# Changelog

All notable changes to **Pico2W DualSense 5 Bridge — OLED Edition** are documented here. This fork tracks [awalol/DS5Dongle](https://github.com/awalol/DS5Dongle) (upstream) and adds an optional OLED status display plus a security/correctness audit pass on the core bridge.

Format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/). Versioning approximates [SemVer](https://semver.org/) with the upstream version stream — the fork shares a major.minor with whatever upstream tag it is rebased on.

---

## [Unreleased]

## [0.10.2-oled-edition] - 2026-12-29

The firmware works exactly as in 0.10.0; only its version changed. This release repairs the configurator app: on Linux it no longer closes when a controller connects while a button has a keyboard key or the mouse ([#30](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/issues/30)).

## [0.10.1-oled-edition] - 2026-12-28

The firmware works exactly as in 0.10.0; only its version changed. This release repairs the configurator app: on Linux, keyboard keys and the mouse from a button now work ([#30](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/issues/30)).

## [0.10.0-oled-edition] - 2026-12-21

### Added

- **Button layouts on the board: they work without the app** (protocol 1.24). The board keeps up to 8 named layouts, and one can run from power-on. A layout holds per button a Press, **Hold**, **Double press**, **With PS**, **Toggle** and **Turbo**, up to three layers, keyboard keys and the mouse, and the gyro as mouse or as the right stick. The PS button can't be moved, and every key, toggle and layer is let go when the controller disconnects, the layout changes or the PC sleeps. The timings are starting values, not yet measured on hardware.
- **Keyboard and mouse on USB only when a layout needs them.** The board adds a keyboard + mouse interface beside the DualSense only while its Keys+mouse setting is on (Settings → Connection → Keys+mouse; the app sets it by itself). Off, the default, the PC sees exactly what it saw before. Not yet tested on every system.
- **Tension: your own adaptive trigger effects, run by the board** (protocol 1.23). Each layout carries an effect for L2 and R2 of up to 4 stages, chosen by how far the trigger is pulled and how long it has been held. Per trigger it either fills in while the game sets no effect or replaces the game's.
- **Rotate the OLED 180°** (issue #28, protocol 1.25, config byte 54: body 55 bytes). For a board whose cable comes from the other side: Settings → Screen & lights → `Rotate 180` on the OLED, or the switch on the board's page in the app. Every screen turns with it (menus, Diagnostics, the dim pulse), and KEY0 and KEY1 swap so each key stays next to its hint on screen. It's saved on the board, so it stays turned without the app. The app's live copy of the screen stays upright. The picture is turned as it's sent to the panel (`src/oled_flush.h`), at no extra cost per frame; a change resends the whole frame. Off by default, and for settings saved by older firmware. Host test: a turned frame puts every pixel at (127 − x, 63 − y).
- **Several boards on one PC** (protocol 1.20). Each board reports its own id, and the app can ask one to show itself: the OLED flashes **THIS ONE** with the board's name and slot, and the LED blinks in step.
- **The controller turns off when the PC sleeps, and the PS button can wake the PC** (protocol 1.14, from upstream). Off-on-sleep is on by default, after the USB bus has been suspended for 3 s. Wake is off by default; with it on and no controller connected, the board shows up as a wake-only keyboard with its own USB ID.
- **Upstream's settings batch** (protocol 1.13): trigger effect intensity, speaker boost, lock volume, microphone and speaker choice, and a status pin. The mute button's light follows the controller's mic mute, and the PC's mute switches and mic volume reach the controller.
- **Mic level and echo cancellation** (protocols 1.16 and 1.17). The controller's own microphone level can be set whatever the PC's slider says, and the controller's echo cancellation is on by default with a switch.
- **1000 Hz polling, disconnect when docked, and one-frame audio reports** (protocol 1.22, from upstream). All three are in OLED Settings; disconnect when docked is off by default.
- **Stick response curves and DualSense Edge buttons** (protocols 1.9 and 1.10). A curve per stick and pairing slot, applied on the board so it works in every game, and the Edge's Fn and back buttons can act as any button or do nothing.
- **DualSense Edge profiles in PlayStation Accessories** (from upstream, issues #29, #155). The Edge's custom profiles show, and a saved profile appears right away. With an Edge connected the OLED Status screen shows its Fn and back buttons. Not yet tested by us: it needs an Edge and PlayStation Accessories on Windows.
- **Pair now on the board.** With no controller connected, KEY0 held 2 s on the Status screen opens a 2-minute pairing window, and the Status screen says what to do, with the time left.
- **Waveshare RP2350B-Plus-W as a build target** (PR #27, exceptioncpp). It is not in releases or the update feeds yet; the Pico 2 W stays the default.

### Changed

- **The Pico 2 W runs at its rated 150 MHz and default voltage, like upstream,** instead of the 320 MHz / 1.20 V overclock. The flash is set up explicitly at boot, which fixes the speaker and haptic feedback never starting on some boards (a core1 crash, issue #15), and core0's Bluetooth/USB path runs from RAM. The original Pico W is unchanged.
- **The board's Settings screen is grouped:** Haptics/trigger, Audio, Connection, Screen & lights, PC sleep and Reset, with plain names and separate `Vibration L` and `Vibration R` (PR #22, thanks to CLF184).
- **Cleaner sound and haptic feedback.** The PC's audio is converted to the controller's rate by a proper filter instead of straight-line interpolation, haptics no longer pick up a buzz from high-frequency content, and Audio Auto Haptics' Mix adds the derived haptics to the game's own instead of squeezing both.
- **Pairing takes only a DualSense or DualSense Edge** (from upstream), and the board no longer scans for controllers forever while idle: it searches only in a pairing window, 2 minutes after every start, a slot switch, forget or wipe.
- **The OLED does less work.** Only changed rows are sent to the panel, Status and Diagnostics redraw only what changed (PRs #20 and #21, thanks to CLF184), and KEY1 changes brightness as soon as it has been held 1.5 s (PR #23, thanks to CLF184).
- **Built with Pico SDK 2.3.1, TinyUSB 98741b5 and ARM's GNU toolchain 15.2.Rel1,** as upstream; upstream made the toolchain change to fix DualSense V2 controllers that failed to reconnect (upstream #235).

### Fixed

- **Phones and other devices can no longer find the board or hold its connection.** The board is never discoverable and accepts an incoming connection only from a controller in one of its slots, or during a pairing window. Stored Bluetooth keys that belong to no slot are dropped at start-up.
- **Another program can no longer unpair your controllers or reset the board through the controller's own interface.** Forget slot, wipe all slots and factory reset work only from the app and the OLED.
- **Saved settings are checked when the board starts.** A copy that fails its check loads the defaults, settings from every earlier release carry over, and saving one thing (the narrator, PC sleep options, the display, a slot switch) no longer changes or saves another setting.
- **A paired controller stays paired** when an authentication fails for another reason than its key, and forgetting one pairing slot no longer unpairs the controller in another. A slot switch, forget or wipe that failed to save now says so.
- **A request to the controller is no longer lost when Bluetooth is busy** (from upstream); it waits in a small queue. Losing the last request at connect left the controller unusable until the 10 s connect watchdog started over.
- **The controller's speaker plays both channels,** the headset gets full volume, mono speaker audio plays in both ears on a headset, and the speaker no longer drops to about half volume after a headset plug or unplug (Linux).
- **Audio buffer minimum raised from 16 to 32** (upstream #252). Below 28 the speaker garbles; a saved 16–31 reads as 32.
- **Malformed input can't crash the board.** A too-short feature-report write from the PC no longer reboots it, a short Bluetooth frame is no longer read past its end, and a feature-report read never gets more bytes than it asked for.
- **The Pico 2 W firmware carries a hash the chip checks before starting it,** so an update cut short should leave the board waiting in BOOTSEL instead of starting a half-written image.
- **OLED screens.** A save on the Settings screen no longer puts back old Lightbar and slot settings, quick taps are no longer missed (CLF184, #19), the Slots screen says when every pairing slot is taken, and every Diagnostics row shows its last counter.

### Security

- **Update feeds are signed only on the maintainer's computer, never on GitHub.** The signing key is no longer stored on GitHub, so a release published with access to the GitHub account alone can't be signed for installed apps.

## [0.9.5-dev.23-oled-edition] - 2026-11-15

## [0.9.5-dev.22-oled-edition] - 2026-11-15

### Added

- **Button layouts on the board: they work without the app** (protocol 1.24, identity [58] bits 0-6; the contract for both repos is `docs/TENSION_BUTTONS.md`). The board keeps up to 8 named button layouts (in the app: Button layouts → Put on the board). One of them can run from power-on, on Windows, Linux and macOS alike, with or without the app. A layout holds the buttons and its own trigger effects (Tension, below). While a layout runs, its buttons replace the board's button assignments; a layout that leaves the buttons alone keeps them, so nothing changes for anyone who doesn't use this. The board checks every rule before it takes a layout, the same rules the app checks. What a layout can do:
  - **Any button does another's job, or nothing:** the 16 buttons the app already remaps, plus the touch pad button and the DualSense Edge's Fn and back buttons. The PS button can't be moved, so the system menu is always one press away, and the PS + Mute restart, the OLED and the app's live view keep seeing the real buttons.
  - **Press types:** per button a Press, a **Hold** (with a time, 0.15-2 s), a **Double press** (inside a 0.15-0.5 s window), **With PS** (pressed together with the PS button; while a layout has one, a short PS press goes out when you let go and a long one after half a second, so the system menu still works), and the switches **Toggle** and **Turbo** (2-30 presses a second; both together are a latched auto-fire). A button with a Hold or Double press can't be held as its plain press any more: that press goes out as a short tap when you let go (the app says so where you set it).
  - **Layers:** up to three over the base, entered while a button is held, switched on and off by a button, or entered by holding a button. A press keeps the job it started with until you let go, even when the layer changes, so nothing is ever left held down.
  - **Keyboard keys and the mouse:** keys with Ctrl, Shift, Alt and Win/Cmd, the five mouse buttons, mouse movement and the wheel. A short press is still typed whole: the modifiers go down 20 ms before the key, the key stays down at least 60 ms and the modifiers 20 ms after it. At most six keys are held at once; a seventh is counted and never sent wrong. The app pauses keys and mouse while its own window is in front (0xF6 0x21), so a key never presses buttons in the app; the pause ends by itself.
  - **Gyro as mouse or as the right stick,** per layout and per layer, always or only while a button holds or switches it on, with speed, invert and a steadiness setting for small movements. It uses the pairing slot's gyro calibration, or the controller's own, and waits until the controller has sent it. As the right stick it needs no keyboard or mouse, so it works everywhere.
  - **Nothing stays pressed:** every key, mouse button, toggle, turbo and layer is let go when the controller disconnects, sends nothing for half a second, the layout changes, the pause starts, the PC sleeps or the wake keyboard comes up.
  - **Live truth** (GET 0xE8): the app sees what the PC really received, copied when the PC took each report, plus the last button's layer, press type and hold timer.
  - **A layout for a game from the app** (0xF6 0x22): it runs while the game runs and is never written to the board's flash; the app's "game ended" (0x12) goes back to the saved choice.

  Every timing above is a starting value, not yet measured on hardware. Ideas from HID Remapper (MIT, Jacek Fedorynski): tap and hold timed from the press, "no layer held = the base", a button that switches into a layer keeps its job there (so no one gets stuck), and fixed-point motion accumulators. The key pacing idea comes from SundayMoments/DS5_Bridge (AGPL-3.0). Ideas only: no code was copied from either. Host tests: the press types on scripted timelines, layers, the keyboard and mouse report bytes, the six-key limit, the gyro's integer math, 0xE8 after a scripted press, and 0x22 writing nothing to flash; shared test data for the app in `tests/host/fixtures/buttons/vectors.txt`.

- **Keyboard and mouse on USB only when a layout needs them** (settings byte 53, identity [59]). Keys and mouse go out through a keyboard + mouse interface that the board adds beside the DualSense only while its Keys+mouse setting is on, from the next time it connects. The app turns the setting on and off by itself when you save (on when a layout on the board, or one a game's profile sends, presses keys, uses the mouse or uses the gyro as the mouse) and reconnects the board; on the OLED it is Settings → Connection → Keys+mouse. Off (the default), what the PC sees is exactly what it saw before, byte for byte (host-tested), and the DualSense part never changes either way. Requests to the new interface never reach the DualSense's reports. Identity [59] says whether the interface is on the bus, whether keys and mouse are paused, and whether the setting is saved on. Not yet tested on every system.

- **Tension: your own adaptive trigger effects, run by the board** (protocol 1.23, identity [49] bit 7; design and wire layout in `docs/TENSION.md`). Each button layout on the board carries its own effect for L2 and for R2. Each trigger runs a small program of up to 4 stages: one of the DualSense's effects (Sony's Feedback, Weapon, Vibration, Multiple Position Feedback, Slope Feedback and Multiple Position Vibration, plus the unofficial Bow, Galloping and Machine) chosen by how far the trigger is pulled (as your trigger calibration corrects it) and how long it has been held there, and a stage can build one of its values with the pull or with the time held. So a bow can tighten as you draw, let go at full pull, and then shake more and more the longer you hold it. Per trigger, a layout either fills in (only while the game has no effect on that trigger; the game wins at once when it sets one, and takes 0.5 s to hand the trigger back so games that switch effects often don't flicker) or replaces the game's effect. The app's Feel it runs what you're editing without saving it. The OLED Trigger Test screen names the layout that runs ("Layout: …"); the screen's own test effects pause it. The effects are encoded as Nielk1's TriggerEffectGenerator revision 6 (MIT, credit in `src/tension.h`). The layouts live in two flash sectors directly below the calibration sector, saved to each in turn, so a power cut during a save keeps the previous copy. Nothing that was already in flash moved: updates and going back to an older release leave the layouts alone, and a factory reset keeps them. Host tests: `tests/host/test_tension.cpp`.

- **Waveshare RP2350B-Plus-W as a build target** (PR #27, exceptioncpp; board definition from upstream awalol/DS5Dongle). RP2350B, the RM2 wireless module (CYW43439) and 16 MiB flash; the board reports itself as "RP2350B-Plus-W" (board type 3 in `boards.json`). Build it with `tools/build_board.sh waveshare_rp2350b_plus_w <version>` or `-DWAVESHARE_RP2350B_PLUS_W_BUILD=ON`; CI builds and checks it on every push. It is not in releases or the update feeds yet, so the app doesn't offer it: install the UF2 by hand (see `boards/README.md`). The Pico 2 W stays the default.

### Changed

- **Protocol 1.24** (was 1.22 in 0.9.5-dev.21): 1.23 adds Tension, 1.24 the button layouts on the board.

## [0.9.5-dev.21-oled-edition] - 2026-11-01

### Added

- **The board says exactly what it is, so an update can be matched to it** (protocol 1.21). A new read-only report, `0xEA` (identity [49] bit 2; layout in `src/fw_identity.h`), gives the board type, the controller persona this image runs and can switch to, the flash size the image was built for and the size measured at start-up, the chip and its package (RP2040, RP2350A or RP2350B), whether settings can be saved, and the display that runs, the displays this image drives and the one chosen for the next start. The UF2 also names its board, persona and displays in its binary info, for the release checks.
- **The display is a setting: Waveshare Pico-OLED-1.3 or none** (0xF6 `0x1B`, identity [49] bit 3). With "none" the board leaves SPI1, the OLED's pins and its two keys alone (no splash, no screen updates, the keys can't press anything), so those pins are free; the identify request still blinks the LED. The choice is saved on its own, outside the settings the app writes, and used from the next start. A board updated from earlier firmware keeps driving the Pico-OLED-1.3, as before.
- **1000 Hz polling** (protocol 1.22, identity [49] bit 4; upstream d54cb89 + e20ce09). Poll rate gets a fourth choice: the controller's latest state sent every millisecond (USB bInterval 1), beside 250 Hz, 500 Hz and Real-time (each Bluetooth report as it arrives). Upstream renumbered its choices; ours keeps Real-time where it was, so a saved poll rate stays what it was. OLED Settings → Connection → Poll rate.
- **Disconnect the controller when it's docked** (protocol 1.22, identity [49] bit 6, settings byte 52; upstream 2e79733 + 3fa663e). Off by default. When on, putting the controller on a dock or charging station (the controller's own "docked" flag, input byte 53 bit 6) drops its Bluetooth link once; lifting it and putting it back does it again, and switching it on again on the dock keeps it connected. OLED Settings → Connection → Drop on dock.
- **One-frame audio reports, for comparison** (protocol 1.22, identity [49] bit 5, settings byte 51; upstream 95dcdbb). The speaker and haptics normally go to the controller two frames per report (the packed `0x39`, the default); "single" sends firmware 0.7.2's `0x36` instead, one haptic and one speaker frame per report at twice the rate, to compare haptic detail (upstream #185) and delay. The narrator's own reports and the haptic feedback test are unchanged. OLED Settings → Audio → Audio pkt.

### Changed

- **Built with Pico SDK 2.3.1 and TinyUSB 98741b5**, as upstream (8b0669a; was 2.3.0 and 2d56dc5). Every name the build moves into RAM for the Bluetooth/USB path was checked against the new sources; Bluetooth's packet dispatch now enters through `hci_transport_packet_handler`, which is moved to RAM too.
- **Pairing takes only a DualSense or DualSense Edge** (upstream 83fcb19). The board's search now asks controllers in pairing mode for their name and takes a gamepad only when its name starts with "DualSense", so a PS4 controller or another gamepad in pairing mode nearby is left alone (upstream #158, #162, #196). The slot rules are unchanged (host-tested).
- **DualSense Edge profiles and controller test results are never read stale** (upstream 8c647e0, done without holding the PC's request). After the PC writes a profile or sends a test command, its next read of a profile (`0x70`–`0x7B`) or the result (`0x81`) waits for the controller's new answer instead of getting the one from before the write: that read is answered "not yet" and the PC asks again a moment later. A result is given once per answer. The profiles are still read ahead at connect.
- **Cleaner sound on the controller's headset jack and speaker.** The PC's audio is converted to the rate the controller plays (48 kHz to its 45 kHz) by a proper filter now (a 32-tap-per-phase polyphase filter) instead of straight-line interpolation. The old way rolled off the top octave (-5.3 dB at 20 kHz) and added faint false tones 3 kHz below high sounds (cymbals, sibilance; -11 to -24 dB); now the filter is flat within 0.05 dB to 20 kHz and those tones are at least 60 dB down. It adds 0.3 ms of delay. The top end is set by the controller's codec, not this filter: Opus codes up to 20 kHz, which the controller's 45 kHz playback turns into about 18.7 kHz, so nothing above that reaches the room (as before).
- **Haptics no longer pick up a buzz from high-frequency content.** Turning the PC's 48 kHz haptic channels into the controller's 3 kHz samples kept every 16th sample and dropped the rest, so anything a game put above 1.5 kHz folded down into the grips as an unrelated buzz. Each sample is now the average of its 16 (a simple anti-alias filter): content that would land at 100 Hz is at least 29 dB weaker, at 500 Hz at least 14 dB; the haptics themselves lose 0.4 dB at 500 Hz and 1.6 dB at 1 kHz. Haptic levels are also rounded to the nearest step instead of cut down, so very quiet haptics no longer vanish and the two directions are treated alike; the haptic feedback test at strength 1 is 32 of 127 instead of 31.
- **Audio Auto Haptics feel as described.** Mix now adds the derived haptics to the game's own instead of squeezing both (a game's full-strength haptics came out at half strength even with nothing added); the sum is only limited near full scale (unchanged up to -3 dB, then a soft knee). The level boost follows the sound's loudness over 50 ms instead of every single cycle, which used to distort low sounds into a buzz. In Fallback the derived haptics fade in and out over 15 ms instead of jumping on and off; the game's own haptics always play at full strength, from their first millisecond, and switching to another mode and back starts Fallback afresh.
- **No click where the mic's delay control skips a frame.** When the mic buffer has held more than it needs for a second, the board skips one 10 ms frame to keep the mic's delay low; the cut was a step in the waveform, audible as a click on quiet passages. The next frame now fades in from the skipped one over 2.5 ms.
- **The speaker and haptic meters show what actually reaches the controller.** They showed the PC's audio as it arrived, so the speaker meter moved while the speaker was muted, off or turned all the way down in the app, and the haptic meter stayed at zero while Audio Auto Haptics or the haptic feedback test were driving the grips. They now show the speaker audio after the app's speaker volume, mute and routing (before the controller's own volume, which the PC's volume slider sets, so the meter doesn't follow that slider; while the narrator speaks it shows the PC's audio she replaces), and the haptics after Auto Haptics, the test and the grip strength (OLED Audio Meters and the app's meters).

### Fixed

- **Settings from older firmware no longer show as unsaved after a one-field save.** Saving the narrator, the PC sleep options or the display on a board whose settings were last written by older firmware left the app's "unsaved" mark on; the save now writes the settings exactly as start-up reads them.
- **A restarted speaker stream no longer plays a piece of the last one.** Stopping and starting playback quickly could let one block (about 10 ms) encoded for the old stream through; each block now carries its stream, and the board drops blocks from an old one.
- **The speaker filter uses less of the audio core's time and is ready sooner at start-up.**
- **A board with less flash than the firmware expects no longer writes its settings to the wrong place.** At start-up the board reads its flash chip's size (the chip's own SFDP table); when it is smaller than the image was built for, nothing is written to flash at all (settings, pairings, button layout, calibration): they work until the board restarts. The OLED says "Small flash: no save" at start-up and `0xEA` tells the app. A chip that doesn't report its size is treated as before.
- **A Pico 2 (without the wireless chip) given the Pico 2 W firmware no longer restarts for ever.** After the third failed start of the wireless chip in a row it stops and the OLED says "No wireless chip found: this firmware is for the Pico 2 W". Unplugging it starts the count again.

- **A too-short feature-report write from the PC no longer reboots the board.** A SET_FEATURE `0x80` (or the DualSense Edge's `0x60`–`0x62`) with fewer than 4 bytes has no room for its checksum; the length wrapped, which overwrote the stack and read far past the end of memory, and the watchdog rebooted the board (the controller dropped and USB re-enumerated). Such a write is now dropped (host-tested).
- **Audio lost on the way to the controller now shows up in the diagnostics instead of being counted as sent.** When the Bluetooth output queue was full, a speaker/haptics report was dropped, but the "BT audio reports out" counter (`0xF5`), the app's Bluetooth rate and the OLED `BT32 out` rate still counted it. Only reports that go out are counted now; dropped ones are counted in a new `0xFD` field (bytes 50–53; hosts asking for the old 50 bytes get what they did before), on a new OLED Diagnostics row `BT drop`, and in `scripts/mic_diag.sh bt-trace`. The one-time report that turns the controller's mic on or off is no longer lost when the queue is full: it waits for room and is sent again.
- **Saving a button layout, the Edge's extra buttons, a calibration or stick curves no longer pauses USB and Bluetooth inside the PC's request.** These saves (0xF6 `0x10`, `0x13`, `0x0D`, `0x14`) erased a flash sector inside the USB control request itself, so USB audio, the controller's reports and Bluetooth stood still for the erase. They now run from the main loop like the settings save (`0x02`): the request answers "pending" in `0xF1` and then OK, INVALID or FAILED, which the app already waits for. A temporary layout or curve (a game's) never touched flash and still answers at once (host-tested).
- **Phones and other devices can no longer find the board or hold its connection.** It was discoverable whenever a pairing slot was empty (nearly always) and accepted every incoming connection with Just Works, so a phone could pair with it ("BTstack" in its Bluetooth list), push one of your controllers' keys out of the board's 4-key store (that controller then had to be paired again) and hold the board's only Bluetooth connection, so the controller couldn't reconnect. The board is now never discoverable (pairing never needed it: the board finds the controller in pairing mode itself, and a paired controller reconnects to it by address), and it accepts an incoming connection only from a controller in one of its slots, or while a pairing window is open (2 minutes after start-up, a slot switch, forget or wipe, and "pair now" on the OLED); anything that hasn't come up as a controller within 10 seconds is disconnected. At start-up the board also drops stored Bluetooth keys that belong to no slot (a phone that earlier firmware let pair), so they can't take one of the 4 key places; a controller paired by firmware without pairing slots (such as upstream's) is paired again once with Create + PS. A device that already knows the board's address can still connect during a pairing window, as a controller being paired must. It also says honestly that it has no display or keys (Just Works, as the controller does). Pairing with Create + PS and reconnecting with PS work as before.
- **Pairing a controller that another slot already holds now says so.** The board skips a controller in pairing mode that belongs to another slot (each controller lives in one slot), but said nothing: the OLED counted the pairing window down and nothing happened. The OLED now shows "Paired in slot 2" (the slot's number as on the Slots screen), so you switch to that slot instead.
- **"HCI errors" on the board page and the OLED Diagnostics screen is a real count.** It was always 0 (`0xFB` [14..17]). It now counts Bluetooth controller errors since start-up: a failed command, a failed connection or authentication, and a disconnect for a fault (a lost link, a timeout; switching the controller off or the board's own disconnects don't count) (`src/bt_policy.h`, host-tested).
- **Pairing can no longer start a second connection to the same controller.** If the board's search for a controller ended on its own at the moment it found one, it sent two connection requests, and the second one's failure could leave the pairing hanging until the 10 s watchdog started over; it also no longer starts a new search while that connection is being made (host-tested).
- **Changing the narrator, the PC sleep options or the display no longer changes another setting.** Each of these is saved on its own, from the settings already saved. On a board whose settings were last saved by 0.9.5-dev.9, the first such save turned the saved PC sleep options into the controller's mic level (nearly silent), and settings that failed their checksum were saved again as if they were good. Those saves now read the saved settings exactly as start-up does (host-tested against the settings pages of every released firmware).
- **Switching the controller slot no longer saves settings you haven't saved.** A slot switch (from the app, the OLED, or a controller from another slot reconnecting) saved every setting in use, including edits the app still showed as unsaved. It now saves only the slot, like the narrator and PC sleep options (host-tested).
- **Another program can no longer unpair your controllers or reset the board through the controller's own interface.** The configurator commands also answer on the DualSense's game-facing HID interface, which any program on the PC that opens the controller can write to; forget slot, wipe all slots and factory reset (0xF6 `0x05`, `0x06`, `0x09`) are now refused there and work only from the app (its own interface) and the OLED. Restarting into BOOTSEL there still works (the developer flashing tool uses it; nothing is lost). Settings, button layouts and calibration can still be changed and saved there, because the terminal tools `scripts/set_ds5.py` and `scripts/remap_test.py` use that interface: a program that opens the controller can overwrite them, but not unpair controllers or factory-reset the board.
- **The start-up screen no longer holds up Bluetooth and USB.** The start-up screen (version and board) stopped the whole board for 1.5 s before Bluetooth and USB started running, after every restart; it now stays on screen just as long while the board already listens for the controller.
- **The narrator on the controller speaks at her real speed and pitch.** Her lines (connected, slot, battery low; all 7 languages) were encoded with 10 ms of audio per frame, but the controller plays a frame in 10.67 ms (the rate the PC's own audio is already resampled for), so every line played 6.25 % slow and about 1.1 semitones low. The lines are now resampled for the controller's rate; the narrator data is also about 38 KB smaller.
- **The Pico 2 W firmware carries a hash the chip checks before starting it.** The RP2350's boot ROM now refuses to run an image whose SHA-256 doesn't match (picotool `seal --hash`), so a firmware update cut short (the cable pulled halfway) should leave the board waiting in BOOTSEL for the update again, instead of starting a half-written image that hangs. The Pico W's chip has no such check.
- **The PC's speaker audio is no longer overwritten when the board falls behind for a moment.** The board read 1 ms of the PC's audio per pass of its main loop, so a run of slow passes let the 16 ms USB buffer fill and the oldest audio be overwritten. It now catches up with up to 4 ms at once.
- **A sound no longer starts with a fragment of the previous one.** When the PC stopped and restarted its audio stream, up to about 10 ms of the last sound's tail (and its haptics) was still waiting in the board and played first. Opening a new stream now drops what the last one left.
- **Mic and speaker audio lost inside the board now shows in the diagnostics.** Four losses had no counter: mic packets dropped because the decoder fell behind, decoded mic frames dropped because the mic buffer was full, 1 ms holes in the mic audio when the mic buffer ran dry, and the PC's speaker audio overwritten because the board fell behind reading it. Each is counted now: `0xFD` bytes 54–61 (the low 16 bits of each count; hosts asking for the old 54 bytes get what they did before), two new OLED Diagnostics rows (`Mic i b u` and `USB ovr`) and `scripts/mic_diag.sh bt-trace`. The mic's last-write counter now also covers the silent slices. A queue that was full could also drop two blocks instead of one when the other core took one at the same moment; it drops exactly one now. Not a fault: saving settings or a new pairing while sound plays pauses the board for the flash write (USB and the mic/speaker processing stop for it, typically some tens of milliseconds), so a short gap in the sound is expected then.
- **The PC's volume slider shows the controller's real volume after a replug.** When the PC asked the board for the speaker volume, it got the app's speaker trim (`Spk volume`) instead of the volume the PC had set, which is what drives the controller's amplifier. After a replug or driver restart the PC's slider could read 0 dB (or the trim) while the controller played at the level set before. It now reads back what the PC set (0 dB, where the amplifier starts, until the PC sets one). The PC's speaker and mic "dB" are positions on the controller's volume steps (speaker: 1 dB per step of 100; mic: the controller's 0–64 mic level, which isn't linear), not measured dB.

### Security

- **Update feeds are signed only on the maintainer's computer, never on GitHub.** The app's update feeds (`latest.json`, `latest-dev.json`) used to be signed by a GitHub Actions workflow with a key stored on GitHub, daily and after each release, so anyone who got hold of the GitHub account could publish a release and have it signed for every installed app. The key is no longer on GitHub: the feeds are built, signed and checked on the maintainer's computer (`tools/publish_feed.sh`) after each release and each Proton build.

## [0.9.5-dev.20-oled-edition] — Release Candidate 2 — 2026-10-18

**Release Candidate 2 for 0.9.5.**

### Fixed

- **A request to the controller is no longer lost when Bluetooth is busy** (upstream awalol d4af34e, "feature report get busy when init"). Requests on the controller's control channel (reading a feature report, a test command, the DualSense Edge's profile unlock, the PC's own feature-report writes such as PS Accessories saving an Edge profile) were dropped whenever the controller still held every Bluetooth buffer: several requests in a row at connect, the Edge unlock's two writes, or a test command while the speaker streams. The last request at connect (firmware report `0x20`) is the one that connects USB, so losing it left the controller unusable until the 10 s connect watchdog started over. A request that can't go out at once now waits in a small queue (`src/ctrl_send.h`, host-tested) and goes out, in order, as soon as Bluetooth has room. Upstream waits up to 100 ms for room instead; the queue never blocks.

### Documentation

- **The READMEs (all 7 languages) are up to date again.** macOS is tested: the macOS smoke test installs and runs the universal app on a real Apple Silicon Mac on every release tag (they said "community-tested"; the development-build release note said it hadn't been tried on a Mac). The OLED Settings section shows the grouped screen from 0.9.5-dev.19 with its real labels. The Proton section points at GE-Proton11-7.2-DualSense, which honours `PROTON_PREFER_SDL` for XInput-only games. Also: current test counts, Sony's names in the English text (light bar, directional buttons, touch pad), and no more mentions of the retired browser tool's tabs.

## [0.9.5-dev.19-oled-edition] — Release Candidate 1 — 2026-10-17

**Release Candidate 1 for 0.9.5.**

### Added
- **Several boards on one PC: each board says which one it is** (protocol 1.20). The identity report now carries the board's own id (the Pico's flash unique id, identity [49] bit 0, [50..57]), the same whatever controller is paired, so the app can tell two boards apart even when the same DualSense has been paired to both (the USB serial stays the controller's MAC, on purpose, for Wine and Steam). And the app can ask a board to show itself (0xF6 `0x1A [tenths]`, identity [49] bit 1): the OLED shows **THIS ONE** with the board's name and the slot in use, flashing, at full brightness for 3 s (up to 10 s), and the board's LED blinks in step, so a board without the OLED add-on shows itself too. The screen wakes for it whatever the dim / off timers say and goes back to what it was afterwards (on, dimmed or off), and the LED goes back to its usual state (`src/identify_screen.h`, host-tested: every frame fits and is centred, the flash, the timer).

### Changed
- **The board's Settings screen is grouped.** It opens on a short menu: Haptics/trigger, Audio, Connection, Screen & lights, PC sleep and Reset, each with how many settings it holds. ✕ (or right) opens a group, ○ goes back to the menu where you left it, and △ saves from anywhere, as before; Reset to defaults and Wipe all slots still need △ held for 2 seconds. The row you're on is a lit bar, and a value you've changed but not saved yet shows in a dark window in that bar until you save. The names are plain words now (`Vibration L`, `Spk volume`, `Wake on input`, `Turn off ctrl` …), the values line up on the right, and a scroll bar on the right edge shows where you are. Only the screen changed: every setting is saved where it was, so nothing changes for the app (`src/settings_menu.h`, host-tested: every row fits at every value, the buttons, and a save still keeps what other screens changed).

### Fixed
- **A save on the OLED Settings screen no longer puts back old lightbar and slot settings** (firmware bug hunt 2026-10). The screen saved its whole copy of the config, taken on the first visit and refreshed only when the app wrote the config, so a lightbar mode or favourite colour chosen on the Lightbar screen, or a slot switch, made since then went back to the old one on flash at the next Triangle save (and after the next boot). A save now starts from the live config and takes only the fields the Settings screen shows from its copy (`src/settings_merge.h`, host-tested). **Reset to defaults** on the OLED also keeps the current slot now, as the app's factory reset does (`config_default_keep_slot`, shared by both).
- **The board's uptime no longer goes back to 0 every 71 minutes 35 seconds.** The OLED Diagnostics `Up:` row and the app's uptime (`0xFB`) read the 32-bit microsecond timer, which wraps there; both use the 64-bit timer now (`0xFB` still sends 32-bit seconds, which last 136 years; host-tested).
- **Every OLED Diagnostics row shows its last counter** (no protocol change). A row has room for 19 characters, and with big counters the last one was cut off (`trig 123456789 / tx`, `Drop r123456 e4567 `). A row now shows its counters exact while the whole row fits, and otherwise compact: rounded down to thousands, millions or billions (`tx 1G`, `raw1234k`; `12k` means 12000 to 12999), and in the Drop row, which has three characters per counter, a tenth of the next unit where a whole one wouldn't fit (`r.1M` = 100000 to 199999). The core1 loop count stays exact so it keeps moving (`src/diag_rows.h`, host-tested: every row fits at any value).
- **A board whose radio fails to start reboots and tries again** instead of stopping until it is unplugged. A failed CYW43 start returned from `main()` before the watchdog was armed, so a one-off failure left a dead board; it now waits 0.5 s and reboots.
- **The controller's mic starts on new audio when the PC opens it again** (headset path, no protocol change). Frames left in the mic's jitter buffer from the last recording (its tail, and frames made up by packet-loss concealment) played first at the next open; they are now dropped when the PC opens the mic. And when the PC closes the mic (or BT Mic goes off) the board stops concealing at once instead of making up frames for another 300 ms, so the Mic PLC counter (OLED Diagnostics, the app) no longer grows by about 28 at every close (`src/mic_session.h`, host-tested; core1 does no extra work).
- **A feature-report read from the PC never gets more bytes than it asked for.** The controller's cached reply was copied whole, whatever the PC's request length, past the end of what it asked for in USB's control buffer; it is now cut to the requested length, as the other replies already were.
- **A short Bluetooth frame is no longer read past its end.** An input report (`0x31`) was used without checking its length: the bridge copies 63 bytes from it, reads the headset bit, and the inactivity check reads its sticks and buttons. A frame shorter than an input report (66 bytes with its header) is now dropped by both, and the mic check tests the length before it reads the frame's flags.
- **A paired controller stays paired when an authentication fails for another reason than its key.** Any failed Bluetooth authentication dropped the controller's stored key and opened a pairing window, so a timeout or a link that dropped half-way meant pairing again with Create + PS. Only a rejected or missing key (HCI Authentication Failure / PIN or Key Missing) does that now; after any other failure the controller reconnects with PS as usual (`auth_failure_drops_key` in `src/scan_policy.h`, host-tested).
- **Output reports the PC sends over USB's control pipe reach the controller.** A DualSense output report (`0x02`: rumble, lightbar, adaptive triggers) sent as a SET_REPORT request (Windows' `HidD_SetOutputReport`, some tools and games) was ignored; only the interrupt endpoint's was forwarded. Both now take the same path.
- **Saved settings are checked when the board starts, and old ones can't come back.** The settings' CRC was checked only right after a save, never at start-up, so a save cut short by a power loss or a damaged sector loaded whatever in-range values it held; now a copy that fails its CRC loads the defaults (the app shows the settings as unsaved). And the copy from before 0.7.0's move of the settings sector was kept: if the new copy was ever lost, the board went back to those old settings. The check now runs over the length the saving firmware wrote, so settings saved before that move by 0.6.x are carried over again: firmware since then checked their CRC over its own body, and once that grew longer than theirs it loaded the defaults instead (0.6.0 to 0.6.8 settings from 0.7.0 on, all of them from 0.8.0 on). The old copy is erased once the new copy is saved and verified, and only then, so a power loss at any point leaves one good copy (on the Pico W that old sector belongs to Bluetooth's pairings and is never touched; host-tested with the flash mock).
- **Settings saved by 0.9.5-dev.9 keep their PC sleep options, and its saved settings no longer set the mic level.** That build kept the PC sleep options right after its 49-byte settings body; newer firmware grew the body over that byte, so after an update it read the sleep options as the controller's mic level (forcing it very low, or to the value of the options) and lost the options. A body shorter than this firmware's now takes the byte after it as its sleep options, and every newer field as its default.

## [0.9.5-dev.18-oled-edition] - 2026-10-17

### Changed
- **No firmware changes since 0.9.5-dev.17.** The same firmware under the new version; this development build's changes are in the configurator app (its CHANGELOG): a click on the controller drawing takes you to that setting, Your report on a game as a Pass / Fail / Not tested test sheet, ratings save on development builds, and quitting the Linux AppImage no longer leaves a crash report.

## [0.9.5-dev.17-oled-edition] - 2026-10-16

### Fixed
- **The controller's speaker plays both channels** (headset audit 2026-10, fix 9). The speaker plays one channel of the stereo stream (the right one), so on Windows, macOS and Linux's stereo Headphones profile anything panned left was lost. Routed to the speaker (Audio output Speaker, or Auto with no headset), stereo is now mixed down to (left + right) / 2 on both channels: a centred sound keeps its level, a hard-panned one plays at half (-6 dB) instead of not at all, and the sum can't clip. Linux's mono Speaker profile (left silent) is never halved, and the headset keeps true stereo (`src/speaker_mono.h`, host-tested: gain, no clipping, every route).
- **Audio buffer minimum raised from 16 to 32** (upstream awalol #252, still open upstream). Since the packed `0x39` report the speaker garbles below an AudioBufferLength of 28 and needs 32 to stay steady. A saved 16–31 (older firmware or app) now reads as 32, the OLED's AudBuf setting goes from 32 to 128, and an app write below 32 lands on 32 (host-tested). No protocol change.

## [0.9.5-dev.16-oled-edition] - 2026-10-16

### Fixed
- **The OLED BT Signal screen reads the signal the way Bluetooth reports it** (no protocol change). On a Classic Bluetooth link the RSSI is dB relative to the receiver's ideal (golden) range, not dBm: 0 means the link is in the ideal range, which is what a board near its controller reads all the time. The screen treated it as dBm (`RSSI: 0 dBm`, `Quality: 100%`), so 0 and anything above −40 dB read the same. It now shows `Signal: −8 dB` (`in range` under it at 0), a bar from −30 dB (empty) to 0 dB (full; above the range counts as full) and `Link:` with the app's words and thresholds (Excellent ≥ −5, Good ≥ −15, Fair ≥ −25, else Weak). The title and the rest of the screen are unchanged. Drawn by `src/signal_screen.h`, host-tested and rendered on the PC first.
- **"No reading" is no longer shown as a perfect signal.** The cached value started at 0 and a failed Read RSSI was only printed, so "no reading yet", "the read failed" and a real 0 looked alike. The board now keeps whether it has a reading for the current link (cleared on connect, on disconnect and on a failed read): the OLED says `Signal: --` with an empty bar and `Link: unknown`, and the app's `0xF9` answers −128 (firmware up to dev.15 sent 0, which apps showed as Excellent). Older apps show −128 as a very weak signal; the app from this build shows "—".
- **The signal read's rate limit works** (PR #18's budget, at most 10 reads a second with one in flight). It counted a request as sent only when BTstack's `gap_read_rssi()` returned 0, but that returns 1 when the request is queued, so the limit never applied. A failed read now also frees the slot for the next one. Host tests pin the wiring (`src/rssi_poll.h`).

### Changed
- **`scripts/set_ds5.py --rssi`** says dB relative to the ideal range (0 = ideal) instead of dBm and prints `unknown` when the board has no reading. The READMEs say the same in all 7 languages.

### Documentation

- **The READMEs show the real OLED.** The screen pictures in all 7 READMEs are now pixel-exact captures read from a board over the vendor interface's `0xEF` mirror (×4, nearest neighbour) instead of simulated renders, the BT Signal picture shows the new golden-range screen, and a live Status screen GIF opens the OLED section. The Development-channel note names 0.9.5-dev.16.

## [0.9.5-dev.15-oled-edition] - 2026-10-16

### Added
- **Pair now on the board** (no protocol change). With no controller connected the board is off USB, so once the pairing window has run out the app can't open a new one; now **KEY0 held 2 s on the OLED's Status screen** (only there, only with no controller) opens a 2-minute pairing window for the current slot. It fires while still held and its release doesn't change screens; everywhere else a KEY0 hold is "next screen" as before, the app's remote long press (1.6 s) can't reach it, and the KEY0 + KEY1 reboot chord cancels it (`src/oled_keys.h`, host-tested).
- **The Status screen without a controller says what to do** (`src/pair_prompt.h`, host-tested; Sony's words per the app's glossary). Outside a pairing window: *Press PS to connect* (*No DualSense paired* when every slot is empty) and *Hold KEY0 for 2 s to pair a DualSense*. Inside one: *Pairing: hold Create + PS*, the time left (*1:59 left*) and a bar; whole seconds, so the screen changes at most once a second (unchanged frames aren't sent to the panel). Boot's pairing window with a paired slot is silent and shows *Press PS*: that controller only needs PS. The old text's "2. Wait for light bar" ran 3 px off the right edge.
- **A status line on every OLED screen** (error pass F1). A save that failed silently now says so for 3 s over the bottom row of whatever screen is up, and wakes a dimmed screen: KEY1 long-press brightness (`Bright: Save FAIL`), the Lightbar screen's mode / favorites when leaving it (`Lightbar: Save FAIL`), the slot a connecting controller switches the board to (`Slot: Save FAIL`) and a new controller's pairing (`Pair: Save FAIL`) (`src/oled_toast.h`, host-tested). The error pass has no SILENT-BUG row left in the firmware.

### Changed
- **KEY1 changes brightness as soon as it has been held for more than 1.5 seconds** (PR #23, thanks to CLF184). It changes one level per hold, before saving the setting. Letting go after a long press no longer waits to apply the change or goes back a page; a short press still goes back.
- **OLED Status redraws only the parts that changed** (PR #21, thanks to CLF184), following CLF184's partial-refresh approach while keeping this edition's scrolling title, layout, battery/charge estimate, and DualSense / DualSense Edge controls. The disconnected page redraws when the paired-slot state or pairing seconds change, so the countdown and progress bar stay live. Returning from another screen, dim mode, a controller disconnect or an expired status line rebuilds the page.
- **OLED transfers only changed framebuffer rows** on every screen, reusing the existing screen-mirror buffer. Boot and every twentieth flush send a complete frame, including when the screen keeps changing.

### Fixed
- **Every boot opens the 2-minute pairing window**, also when the current slot already holds a controller (owner decision 2026-10-15; was one 38 s inquiry). With a paired slot it is silent: the OLED stays *Press PS to connect*, PS connects that controller at once and ends the window (keeping radio time for audio and haptics), and a controller that lost its pairing re-pairs with Create + PS for the whole 2 minutes. The empty-slot pairing screen and countdown are unchanged (`src/scan_policy.h` `open(..., shown)`, host-tested, including that every Status frame of the silent window is the plain *Press PS* screen).
- **The CPU screen and the app's CPU card no longer stall the main loop** (loop pass batch 2). The die temperature was the average of 256 blocking ADC reads (~0.5 ms in one pass, 10 times a second on the CPU screen and on every `0xFC` read), which the USB audio and Bluetooth paths waited behind; now 32 (~64 µs), with the same slow average on top.
- **Opening the OLED CPU screen no longer stalls the main loop** (cache pass batch 5). It re-measured the system clock with the on-chip frequency counter on every entry, a busy-wait of a few ms on core0, though the clock is fixed at boot. Now one measurement (`measured_clk_khz()`, on first use) serves the CPU screen and the app's `0xFC` alike (host-tested: measured once over repeated reads).
- **No heap use on the main loop while the controller answers a test command** (lifetime pass batch 3). The colorway read and the app's controller tests copied the cached `0x81` reply into a new `std::vector` on every main-loop pass (up to ~3 s per connect / test); they now read it into a stack buffer (`bt_feature_copy`), and the requests that don't need the answer back (`bt_request_feature`: the connect-time reports, re-asks, Edge profile fetches, host GETs of Edge profiles before they're ready) no longer copy it at all. Host-tested: no allocation over 2 s of polling.
- **The dongle no longer scans for controllers forever while idle** (upstream awalol #158, #162, #196; upstream PR #171 for the reconnect side). With no controller connected it restarted a 38 s Bluetooth inquiry back to back, for hours: radio time and heat while the PC slept, slower reconnects (the inquiry competes with the page scan a paired controller uses when PS is pressed), and an empty slot grabbed other hosts' pads and phones in pairing mode. Inquiry now runs only in a pairing window (`src/scan_policy.h`, host-tested): 2 min after every boot (silent when the current slot already holds a controller, see above), 2 min after a slot switch, forget or wipe (app or OLED Slots screen; switching to an empty slot is how a new controller gets paired) and after a failed authentication (the controller has to be paired again); with nothing paired in any slot, one inquiry per minute of quiet after that. A connected controller closes the window. Paired controllers reconnect exactly as before, by paging the dongle (page scan stays fast while none is connected). A slot switch while idle also kept the inquiry cancelled (stop and start in the same pass; BTstack refuses the start while the cancel is pending): the running inquiry now just continues under the new slot's filter.
- **The mic delay no longer creeps up from 30 to 80 ms** (headset audit 2026-10, finding 5). The mic jitter buffer pre-fills 3 frames (30 ms) and had no level control: a Bluetooth burst (a late frame that Opus PLC already concealed, then arrived anyway) or the controller's clock running faster than the PC's left extra frames queued for good, up to the 8-frame cap. Now, when the buffer's lowest level over 1 s stayed above 3 frames, that excess is dropped, one frame at a time, each a quiet one (a pause in speech) if one comes within 0.5 s (`src/mic_level.h`, core0 `mic_drain`, host-tested with a latency simulation: clock drift 74.5 → 32.5 ms average, a 3 % burst link 69.8 → 54.8 ms). The 30 ms cushion is never touched. Counted for diagnostics: `0xFD` [44..47] frames dropped, [48] the level now, [49] the highest this mic session (`scripts/mic_diag.sh bt-trace` prints them); no protocol change.

## [0.9.5-dev.14-oled-edition] - 2026-10-16

### Added
- **Every build checks that a firmware update can't reach your saved setup.** Settings, pairing slots, button assignments, calibration and the controllers' link keys live at the end of the flash; `tools/check_flash_reserved.py` reads where that area starts from the built firmware and fails the build if the firmware image, or any block of its UF2, would overwrite it. It runs on the standard, 320 MHz and Pico W builds and on every release.

### Changed
- **OLED Settings has separate Hap Left and Hap Right controls** (PR #22, thanks to CLF184) in place of the linked Hap Gain item. Each grip is adjusted independently with the D-pad, then applied and saved with Triangle. Saving or resetting settings also keeps the current screen brightness in sync with the stored setting.
- **The README in all 7 languages the app ships** (Chinese, German, Spanish, French, Japanese and Brazilian Portuguese besides English), with one language bar at the top; it now points to the Development channel, says how updates and firmware installs work, and how the firmware is built and tested. `tools/check_readmes.py` keeps them in step on every build.

## [0.9.5-dev.13-oled-edition] - 2026-10-15

### Added
- **Controller buttons for the OLED from the app** (protocol 1.19, identity [46] bit 7). 0xF6 function `0x19 [button, hold ms lo, hi]` presses the D-pad, △ ○ ✕ □ or R1 for the OLED screens only: Settings (▲▼ select, ◀▶ adjust, △ save, △ held 2 s for Reset / Wipe), Slots (▲▼, △ switch, □ held 1.5 s forget), Lightbar (R1 mode, △ ○ ✕ □ save a favorite), Trigger Test (△ next preset) and Diagnostics (▲▼ scroll). A hold lasts as long as asked (up to 5 s), a tap 100 ms; the press wakes the screen and acts once it's on. Games never see these presses: the controller's report to the PC is untouched. Settings, Slots and Diagnostics take them without a controller connected; Lightbar and Trigger Test need one. Up to four presses queue, a fifth answers BUSY, a bad button or hold answers INVALID. Host-tested (`tests/host/test_oled_vpad.cpp`).
- **Lightbar favorites:** a quick △ ○ ✕ □ tap on the Lightbar screen could fall between two 10 Hz frames and not save; the buttons are now read every pass, like R1.
- **Press KEY0 / KEY1 from the app** (protocol 1.18, identity [46] bit 6). 0xF6 function `0x18 [key, press]` (key 0 KEY0, 1 KEY1; press 0 short, 1 long) plays a press through the same logic as the board's keys: it debounces, wakes the screen and navigates exactly like a finger (KEY0 next screen; KEY1 short back, long next brightness level), with or without an OLED wired. It runs from the main loop, never inside the USB request; up to four presses queue, a fifth answers BUSY, and bad arguments answer INVALID. The key logic moved into `src/oled_keys.h` unchanged, so it is host-tested now (`tests/host/test_oled_keys.cpp`).

## [0.9.5-dev.12-oled-edition] - 2026-10-14

### Changed

- **OLED: the Settings menu is one table, and Diagnostics redraws only the rows that changed** (PR #20, thanks to CLF184). Every setting keeps its label, range, step and storage; adding a setting is now one row instead of three places. Coming back to Diagnostics from another screen or from the dim display redraws it in full. Test-flashed on a real board: Settings, Diagnostics scrolling, screen switching and dim/wake.

## [0.9.5-dev.11-oled-edition] - 2026-10-13

## [0.9.5-dev.10-oled-edition] - 2026-10-13

### Added
- **Echo cancellation: the controller's own, on by default, with a switch** (protocol 1.17, identity [46] bit 5). The DualSense has echo cancellation for its microphone (SetStateData AudioControl [7] bit 2, EchoCancelEnable; Apple's DualSense driver calls it `echoCancelEnable`), and nothing turned it on: the connect-time state sent AudioControl 0x08 (noise cancellation only), and on Linux hid-playstation sends AudioControl 0 or 0x30 (the output path only) on every headset plug or unplug. So the PC's own sound coming back into the microphone (a voice chat, the app's Mic Test playing you back) was heard again, louder the higher the volume. One byte appended to the config body (`mic_echo_cancel`, 51 bytes now): 1, the default, sets EchoCancelEnable in every report that sets AudioControl (a game's, the PC driver's, the connect-time state; the rest of the byte stays as the game set it) and sends it at once on a change; 0 leaves the bit as the game sets it (off unless a game turns it on). Older apps (50-byte body) never see or change it, and a config saved by older firmware starts it on. On the OLED: Settings → `Echo Cancel` (after `Mic Lvl`). `src/state_override.h`, host-tested.
- **Mic level: the controller's own microphone level, set from the app** (protocol 1.16, identity [46] bit 4). One byte appended to the config body (`mic_level`, 50 bytes now): 0, the default, follows the PC's mic level as before (the USB mic volume, 0..48 dB, as the controller's VolumeMic 0..0x40); 1..64 sets the controller's VolumeMic to that level whatever the PC's slider says, the same on Windows, macOS and Linux. The controller has exactly one mic level (VolumeMic, an absolute, non-linear byte that tops out at 0x40; no mic pre-gain like the speaker's), so the setting replaces the PC's level instead of stacking on it: a product of two levels could only make the mic quieter, which the PC's slider already does. The PC's mic mute still works. While it is set, a game report that sets the mic volume carries this level instead (Lock volume still drops the game's change altogether), the connect-time state carries it, and a change is sent at once; back at 0 the controller gets the PC's level again. Older apps (49-byte body) never see or change it, and a config saved by older firmware starts it at 0. Identity [48] reports the PC's mic level (as VolumeMic), so the app can warn when following the PC means a silent mic: on Linux the DualSense's hardware capture volume is whatever ALSA restored at boot (PipeWire only uses software volume), often 0. On the OLED: Settings → `Mic Lvl` (after `Mic In`; `PC` or 4..64 in steps of 4). `src/state_override.h`, host-tested.

### Fixed
- **The OLED Slots screen says when every pairing slot is taken**: with all 4 slots full the dongle stops being discoverable and only accepts the current slot's controller, so a new controller doing Create + PS just blinked until it gave up, with nothing saying why. With all slots full and no controller connected, the footer now reads "All full: forget one" instead of "Press PS to connect" (forget one with Square held on a connected controller, or from the app). `src/slots_footer.h`, host-tested.
- **Forgetting one pairing slot unpaired the controller in another**: one controller could end up in two slots. A controller connecting by itself (pressing PS pages the dongle, and an incoming connection isn't filtered by slot) while the current slot was empty was paired into that slot too, though another slot already held it. BTstack keeps one link key per Bluetooth address, so forgetting either copy dropped the key both shared: the other slot's controller could no longer authenticate and dropped out, and switching back to its slot couldn't bring it back without pairing it again (Create + PS). Now a controller that is already in a slot takes the dongle to its own slot when it connects (the app and the OLED show that slot as current), so it is never paired twice; forgetting a slot keeps the link key while another slot still holds the same controller; and forgetting the current slot while that controller is connected moves to its other slot instead of disconnecting it. Forgetting a slot never disconnects a controller on a different slot. The OLED Slots screen says `Press PS to connect` instead of `Tri=sw Sq hold=wipe` while no controller is connected (Triangle and Square are the controller's buttons). `src/slots.cpp` `slot_for_controller()`, host-tested.
- **A slot switch, forget or wipe that failed to save said it worked**: when the flash save failed (it can, when core1 doesn't let go of flash in time), switching, forgetting or wiping a pairing slot still answered OK to the app, and the OLED still said "Switched!" / "Wiped!" / "Slots wiped!". The change was then lost at power-off. Now the app gets `CMD_RESULT_FAILED` and the OLED says "Save FAIL" / "Wipe FAIL". Saving the Edge's extra buttons when the flash save fails now answers `CMD_RESULT_FAILED`; it used to answer `CMD_RESULT_INVALID`, so the app said "rejected" though the buttons were applied. Found by the error pass (`tools/list_errors.py`; every failure path in `src/` now has a verdict, gated in CI). Host-tested.
- **The narrator's "Connected, let's play" lost its start on every connect** (and her lines dropped pieces): the line started a fixed 2.5 s after the link, straight into a speaker path that had carried no audio, with her first word 100 ms into the clip, and the dongle sent her reports every 20 ms while the controller plays one per 21.33 ms (6.7 % too fast for its buffer). Now the connected line waits until the path is ready (the controller's input steady for 0.3 s, the connect-time state sent, and the PC's speaker volume set and quiet for 0.3 s; never before 0.8 s, and at 2.5 s at the latest, the old fixed start), a cold path gets 0.3 s of silent Opus frames before a line and 85 ms after it, and her reports go out at the controller's own rate (`src/voice_cue.h`, `src/report_clock.h`, shared with the haptic feedback test). The line still plays straight from the flash bank, pre-encoded; nothing is decoded on the dongle.
- **The speaker dropped to about half volume after a headset plug or unplug** (Linux): the kernel's DualSense driver sends the controller's audio routing (AudioControl 0 on plug, 0x30 on unplug) and the dongle forwarded it as it was, which cleared NoiseCancelEnable (bit 3), the bit without which the speaker plays at about half level (upstream awalol b821623, #263). The dongle now keeps that bit set in every report that sets AudioControl, a game's included (no known game turns it off; SDL never sends the section), and in its own mic-choice push. Echo cancellation's bit is unchanged.
- **The headset never got full volume**: the PC's volume reached the controller's headphone amp as the speaker amp's number (0..100), but the headphone amp goes to 127, so 0 dB on the PC gave 100/127 (79 %; 63 % at Linux's restored −20 dB). The headphone amp now gets the same position scaled to 0..127; the speaker amp is unchanged (0..0x64). `src/amp_volume.h`, host-tested.
- **Mono speaker audio played in the right ear only on a headset** (Linux): the DualSense's "Speaker" output (the PipeWire/PulseAudio profile "HiFi (Mic, Speaker)", alsa-ucm-conf) writes its mono signal to USB channel 2 only and leaves channel 1 silent, and the dongle sends channels 1/2 as the speaker stream's left/right. With Audio output on Auto and a headset plugged in (or on Headset), the app's speaker test, the narrator's host-side lines and anything else on that output came out of the right ear only. Now, while the speaker stream goes to the headset and channel 2 has carried sound for 100 ms with channel 1 exactly silent, channel 2 is played in both ears; the first non-zero sample on channel 1 ends it at once, so stereo from the "Headphones" output or a game stays stereo. The speaker itself is unchanged. `src/speaker_mono.h`, host-tested.

## [0.9.5-dev.9-oled-edition] - 2026-10-13

### Added
- **DualSense Edge profiles in PlayStation Accessories over the dongle** (upstream awalol 8a2f576, issues #29, #155): the app showed the Edge's custom profiles empty ("not assigned"), and a saved profile only appeared after reopening it. The controller fills its profile reports 0x70–0x7B only after a SET 0x80 [0x70, 0x01], which a native Bluetooth host sends at connect and the dongle didn't. Now, when an Edge connects, the dongle sends what a native host does (SET 0x65 = the firmware report 0x20 echoed, then the 0x80 unlock), waits the 4 s the controller needs, and reads 0x70–0x7B one every 80 ms (all at once overflows the controller's control channel and drops some). Until that is done the app's profile reads are refused, so it retries instead of keeping an empty list; USB isn't held back. After a profile is written (0x60–0x62) the dongle repeats the unlock, polls 0x81 six times as the app does, and reads the profiles again 5 s later, so the save shows right away. The configurator's colorway read and controller tests use the same controller command slot (0x80/0x81) and now wait for this sequence (and it for them): on an Edge the model and colorway arrive about 5 s after connect instead of 1.5 s. Upstream's 0x65 offsets were adapted to our feature cache, which keeps the report id. A DualSense is untouched. `src/dse.cpp`, host-tested (order, timing, refusal, re-read after a save, and the shared slot).
- **The controller turns off when the PC sleeps** (upstream awalol 9923ce3, caaff10, 9ddb181; on by default, as upstream): once the USB bus has stayed suspended for 3 s the dongle drops the controller's Bluetooth link and the DualSense turns itself off, instead of staying on until its inactivity timeout. The 3 s ride out USB hubs that idle the bus while the PC is awake (upstream #148, #174), and a USB reconnect the dongle does itself (0xF6 0x03, a mode switch) never counts as a sleep. While the PC sleeps the dongle never leaves or rejoins the bus, so a controller coming and going can't hot-plug-wake it; after the PC wakes with no controller, the leftover DualSense disappears after 2 s (upstream edec7f7) unless a controller comes back first.
- **The PS button can wake the PC** (upstream awalol edec7f7 / c67c7f6; off by default, as upstream): with "PS wakes the PC" on and no controller connected, the dongle shows up as a wake-only keyboard, which the PC arms for USB remote wakeup while it sleeps. Pressing PS (the controller reconnecting) or any button wakes the PC, and the keyboard then presses F15 twice so Windows turns the screen on and stays awake; then the dongle becomes the DualSense again. With a controller connected the dongle is the DualSense exactly as before (same 289-byte HID descriptor, same interfaces); the only difference with the option on is the remote-wakeup bit in its configuration descriptor, so a PC that allows it can also be woken by a connected controller. Unlike upstream, the wake keyboard has its own USB ID (2E8A:000A, "DS5 Dongle Wake Keyboard") instead of Sony's, so Linux's hid-playstation, Steam and games never take it for a DualSense and Windows keeps it apart from the DualSense (the configurator's WinUSB binding is not affected); and there is no BOS / Microsoft OS 2.0 descriptor and no forced remote wakeup: the dongle signals wakeup only when the PC enabled it, never in the first 50 ms of a suspend, at most 3 times per sleep, and every wait has a time limit. Not in the serial (debug) build, which stays on the bus for its console.
- **Settings for both** (protocol 1.14): identity [46] bit 2 and [47] (bit 0 controller off when the PC sleeps, bit 1 PS wakes the PC), set and saved with 0xF6 0x17 [bits] on their own (other unsaved edits stay unsaved). They are kept after the config body (`Config::power_flags`), not in it, so the 0xF7 config read and older apps are unchanged. On the OLED: Settings → "Sleep CtrlOff" and "PS Wakes PC" (after `Mic In`, before Reset).
- **Upstream's settings batch ("batch 3/5", awalol), protocol 1.13.** Seven settings appended to the config body (49 bytes now; a config saved by older firmware keeps every setting and starts these at their defaults, which change nothing):
  - **Trigger effect intensity** (upstream a109481, 8f42593, 0fba807, a7824d9): adaptive trigger resistance weakened in 10 steps (`trigger_reduce`, the controller's TriggerMotorPowerReduction). 0, the default, is the game's own strength: the game's report goes out exactly as it sent it. That is upstream's fix for its #228 regression (v0.7.2 re-sent a latched controller state with every section allowed on each game report, so triggers came out weak or gone); our forward already sent the game's own report (#11), and the setting only changes that one nibble. Unlike upstream, the rumble reduction next to it stays the game's.
  - **Speaker boost** (upstream cc9be13): the controller amp's pre-gain 1..7 (`speaker_gain`); 0, the default, leaves it to the game. Our speaker volume (digital gain in dB) is unchanged and separate. Upstream defaults to 2; ours stays at the game's so nobody's sound changes.
  - **Lock volume** (upstream ca1af99): games can't change the controller's speaker, headset or mic volume, mute or mute light; the PC's own volume and mute still apply.
  - **Microphone and speaker choice** (upstream ea93fad): the mic as Auto / Built-in / Headset (`mic_select`; off stays the existing BT Mic switch, so there's one off switch), the PC's audio on Auto (headset when one is plugged in) / Speaker / Headset / Off (`speaker_select`; Off also skips converting and encoding it, as with no encoder; the narrator still speaks). At connect the dongle used to force the built-in mic; Auto, the new default, lets the controller use a headset's mic when one is plugged in, as on a PS5. The noise-cancel bit the speaker needs is kept (we never had upstream's b821623 bug).
  - **Status pin** (upstream 86da98c, #225): a GPIO that is high while a controller is connected, or gives a 200 ms pulse when one connects (e.g. an LED or a PC's power header). Only pins nothing else uses: GP2-7, 13, 14, 16, 18-22, 26-28 (not the UART, the OLED HAT's pins or the radio's). The main loop follows the connection and the setting, so a pin that's changed or turned off is released.
  - The OLED Settings screen has `TrigEff`, `SpkBoost`, `VolLock`, `SPK Out` and `Mic In` (Reset and Wipe moved down). The status pin is set from the app only.
- **The mute button's light follows the controller's mic mute** (upstream a7824d9), as on a wired DualSense.
- **The PC's mute switches and mic volume reach the controller** (upstream cfca2a5): mic mute, speaker/headset mute, and the mic level (0..48 dB as the controller's 0..0x40, the level it had before; upstream sends the dB number, max 48). Speaker mute still also zeroes the speaker audio, as before.
- **The app's haptic feedback test vibrates steadily for its whole 3 s** (protocol 1.15, identity [46] bit 3): 0xF6 0x0E takes an optional duration, `[side, tenths]` (0.1–5 s; 0 stops; without it 0.5 s as before, so older apps work unchanged). The test is now an HD haptics vibration the dongle generates itself, a steady 125 Hz wave on the chosen grip(s) at each grip's haptics strength (strength 1 a quarter, 4 and up full), sent in the haptic channels of the 0x39 audio report the way games' HD haptics are: in place of the host's haptics while the PC streams audio, otherwise in the dongle's own reports at the haptic packet rate (the narrator's line rides along if she is speaking). It runs for exactly that long, then stops; a new test replaces the running one with no gap. Before, the app repeated 0.5 s pulses, which felt like three little bumps, and the classic-rumble version that followed still pulsed.
- **Debug builds (`ENABLE_SERIAL`) wait up to 5 s for a serial terminal at boot** (upstream 356b69c waits for ever), so the boot log isn't lost.

### Changed
- **A fresh or reset config uses 500 Hz polling** (upstream 501d435) instead of 250 Hz. Only an erased or invalid setting takes the default: a saved rate is never changed.
- **Protocol 1.13** (identity [46] bit 1): a config GET (0xF7) of the full 63 bytes still answers the 42-byte 1.6 body with the remap block at 42, so older apps keep finding their remap; a shorter GET answers the whole 49-byte body (apps from 1.13 ask for `sizeof(Config_body)`). A config write may carry all 49 bytes; older apps' 42-byte writes leave the new fields alone.
- **Haptics are cut from 48 kHz to the controller's 3 kHz by taking every 16th sample** (upstream awalol 4929996) instead of running them through the WDL resampler. The resampler was set to plain linear interpolation at an exact 16:1 ratio, so it was already doing exactly that: the bytes sent to the controller are the same (a host test checks the new code against WDL itself over ten minutes of audio, and over short USB reads), with less work on core0 for every 1 ms USB audio packet. Audio Auto Haptics, the per-grip gains and the narrator are unchanged. Upstream put the resampler back an hour later (91b3a28) without giving a reason; the test shows the output is identical either way.
- **Built with Pico SDK 2.3.0, a newer TinyUSB and ARM's GNU toolchain 15.2.Rel1** (upstream awalol 994f310, 898c352 and 76690ab), instead of SDK 2.2.0, TinyUSB 0.20.0 and 14.2.Rel1. Upstream made this change to fix DualSense V2 controllers (CFI-ZCT2W / BDM-060) that failed to reconnect or put the dongle into watchdog reboot loops (upstream #235). TinyUSB is pinned to the same commit as upstream: 0.21.0 plus later fixes (hathach/tinyusb#3758). The USB descriptors are byte-for-byte unchanged (the 289-byte DualSense HID descriptor, UAC1 audio and the configurator interface), and the Bluetooth/USB hot path is still in RAM: TinyUSB 0.21 renamed its FIFO copy functions, so the RAM placement now uses the new names and `tools/check_ram_residency.sh` checks them. Building from source: the pins are in `tools/toolchain.env`, `tools/install_toolchain.sh` sets up the pinned toolchain, SDK and TinyUSB in one go, and the build refuses a TinyUSB other than 0.21.
- **`bt_write` no longer clears its 672-byte send buffer before every report** (upstream awalol 4929996): only the report's own bytes are ever sent, so this was wasted work on core0 for every 0x39 audio report and every forwarded output report.
- **Without a speaker encoder, core0 no longer prepares speaker audio** (adapted from upstream awalol 4929996, which skips that work when the speaker is off; we have no speaker-off setting): until core1 has its encoder, or for the whole session if it couldn't get the memory for one (issue #15), the speaker PCM was converted and queued only to be thrown away. Haptics and the narrator are sent exactly as before. In that state the Diag `Drop r` count and `raw_push` now stay at 0 instead of climbing; the encoder-failed flag (0xF5 `c1_flags` bit 1) still reports it.

### Fixed
- **DualSense Edge detection no longer depends on a GET 0x70 probe** (upstream awalol 2efc855): the dongle tells an Edge from a DualSense by the firmware report 0x20 it already reads at connect (software series byte [22] = 0x44 on the Edge). Before, it waited for a DualSense to refuse report 0x70 with a handshake, so a DualSense firmware answering differently would never have connected to USB. 0x20 is now read last at connect, so 0x09/0x22/0x05 are still cached before USB connects; an Edge then gets its profiles read (below).
- **An Edge in DS5 mode no longer gets a failing "firmware update available" in PS Accessories** (upstream ae83907, issues #194, #197, #198): the host now reads a DualSense firmware report 0x20 (the latest known DualSense firmware, pinned in `src/fw_report.h`) instead of the Edge's, which under the DualSense ID made PS Accessories offer a DualSense update that then failed (FW-000007-5). Only an Edge presented as a DualSense gets it: a DualSense in any mode and an Edge in Auto or DSE mode still get their real report (native game triggers), and the app's Controller info still shows the Edge's real firmware.
- **The 0xFE mic-debug dump fits the 63-byte reply cap**: it wanted 82 bytes (length + 80 frame bytes), so its last 19 bytes were silently cut off. It now answers 63: the longest 0x31 frame's length, then its first 61 bytes (`MIC_DEBUG_FRAME_BYTES`, also the capture size). No script or app reads it; the host test now checks that no GET answers more than 63 bytes, with no exceptions.
- **Quick taps on the OLED's controller-driven screens are no longer missed** (CLF184, #19): Slots, Lightbar, Trigger Test, Diagnostics and Settings read the controller's buttons only when they redrew (10 times a second), so a tap shorter than a frame could be lost. They now read them on every main-loop pass. The Slots screen's header, addresses and help line fit the 20-character display, and "Switched!" / "Wiped!" show in the footer instead of over the header.
- **Audio Auto Haptics' Fallback mode engages again after a game's own haptics stop** (CLF184, #18): it decided "the game sends HD haptics" from the Audio Meters' held peak, which only fell while the OLED meter or the app read it; with neither, one loud haptic moment kept Fallback off. It now looks only at the haptics in the current USB audio packet (threshold and 100-packet delay unchanged).
- **The audio meters read the same however often they're read** (CLF184, #18): each read used to lower the shared peak, so the app's diagnostics polling made the OLED meter fall faster, and with nobody reading a peak stayed up. The level now falls with time since the peak, at the rate the OLED meter fell before (about -20 dB in 1.7 s), and a full-scale sample shows full instead of 0.
- **Signal strength reads no longer flood the controller link** (CLF184, #18): every read of the RSSI (OLED BT Signal screen, app 0xF9) sent a new Bluetooth RSSI request. Reads still return the last value, and now ask for a new one at most 10 times a second with one request outstanding. Nothing polls it during gameplay.
- **The app's performance report never shows a half-written reading** (CLF184, #18): if a timing stage was mid-update through every retry, the report used the torn values; it now repeats that stage's last complete reading.
- **OLED Settings' "Saved!" / "Reset!" messages show in the footer for 2 s** (CLF184, #18) instead of over the title until the next message; the (*) unsaved marker clears only when the save succeeded.

## [0.9.5-dev.8-oled-edition] - 2026-10-13

### Changed
- **Core0's Bluetooth/USB hot path now runs from RAM on the Pico 2 W** (ported from upstream awalol B.1–B.4, a2772a9, 57f185b and the rest of A.1): our Bluetooth handlers, `bt_write`, `on_bt_data`, `interrupt_loop`, `audio_loop`, `audio_bt_task`, `mic_add_queue` and the CRC32 table, plus BTstack's HCI/L2CAP dispatch and TX pumps, the CYW43 SPI transport and SDPCM pump, and TinyUSB's FIFO, task, HID report and audio class data paths, so none of them wait on the flash cache that the OLED and BTstack keep evicting. Costs ~39 KB of SRAM (core1 still has room for the speaker encoder and mic decoder). `tools/check_ram_residency.sh` checks every one in CI and releases. The original Pico W keeps them in flash (its RP2040 has no RAM to spare).
- **The dongle now runs the Pico 2 W at its rated 150 MHz and default voltage, like upstream** (awalol v0.7.0: a023371, 99da904, e5d99f0): cooler and within the chip's specs, instead of the 320 MHz / 1.20 V overclock inherited from upstream (1.20 V is above the RP2350's 1.16 V maximum). The core voltage is set back to the default 1.10 V at boot, including on dongles upgraded from the 320 MHz firmware (the RP2350 keeps the old voltage until it is unplugged). The flash is now set up explicitly at boot, which fixes core1 crashes on some boards (issue #15). The original Pico W is unchanged (200 MHz). Building from source: `-DDS5_CLOCK_KHZ=320000` still builds the old overclock as a fallback for this release; the build refuses a Pico 2 W setup without the boot-time flash setup, and `tools/check_xip_setup.sh` checks every CI and release build for it.
- **CI builds with ARM's official GNU toolchain 14.2.Rel1** (as upstream 425061f) instead of Ubuntu's `gcc-arm-none-eabi` package, so every build uses the same compiler.

## [0.9.5-dev.7-oled-edition] - 2026-10-13

### Changed

- **Release and CI gates (quality pass F41-F43):** `tools/check_gitlinks.sh` fails the build when `lib/opus` or `lib/WDL` stops being a submodule gitlink (a committed symlink broke every fresh checkout once, 5d869f1); `tools/release.sh` and the release workflow now run the host unit tests before building the UF2; and `tools/check_ram_residency.sh` checks every CI and release ELF for core1's RAM rule (no `__memcpy_chk` / `__memset_chk` / `__memmove_chk`, and core1's entry, the libopus encode / decode entry points, the resampler's hot methods, the queue ops and our `memcpy` / `memset` / `memmove` in SRAM), which before was only visible on hardware as the OLED's `Drop r` count.

### Fixed

- **Controller health test (protocol 1.12) hardening:** a page the controller answers twice (a re-asked GET) is kept once, where it used to land unblanked at the next page's offset; for 1 s after a test ends, a late reply of ours (it may hold the serial) is dropped from the feature cache instead of being served to a host GET 0x81; while a test runs and during that second, a host SET 0x80 is not forwarded and a host GET 0x81 is refused (stalled), so neither takes the test's pages, and a 0x81 reply that isn't the test's is no longer thrown away; and a 0xF6 0x16 sent in the loop pass the controller connects in answers FAILED instead of being accepted and then reported as "no controller".
- **Per-stage timings (0xFC) could read half the real average:** reading a stage while core1 halved its sum and count could pair the new sum with the old count. Each stage now has a sequence number the reader checks (a seqlock); a host test with a writer thread checks it.
- **The Status title's scroll froze for up to ~36 minutes** (local builds, whose version label is longer than the title's space) when the Status screen had been away for more than ~35 minutes: its timer was 32-bit microseconds. It is 64-bit now (`src/title_scroll.h`, host-tested).

## [0.9.5-dev.6-oled-edition] - 2026-10-12

### Added

- **Core1 start-up stage in the diagnostics (issue #15):** when the dongle's second core never starts its loop, the 0xF5 audio counters now say which start-up step it stopped in (registering for flash lockout, starting its cycle counter, reading the free memory, creating or setting up the speaker encoder and resampler, creating the mic decoder), in bits 3..6 of the core1 flags byte [60] (9 = running). Older apps read the flags and counters as before; `scripts/audio_diag.py` prints the stage.

- **The DualSense Edge on the OLED, for the first time:** with an Edge connected, the Status screen shows its Fn buttons and back buttons (LB / RB) and lights them as you press them.

  ![The OLED Status screen: DualSense, DualSense Edge, and the Edge with its buttons pressed](https://raw.githubusercontent.com/MarcelineVPQ/DS5Dongle-OLED-Config-Web/master/docs/screenshots/oled-status-dualsense-edge.png)

- **Controller health & info (protocol 1.12):** the configurator can show the connected controller's own firmware (build date, hardware, main / SBL / DSP versions, Bluetooth patch), its lifetime counters (play and charge time, haptics and trigger time, charge cycles, connections, button presses, stick travel) and its battery voltage. GET 0xEB (vendor interface only; wValue's high byte picks the header, the firmware info or a result page) and 0xF6 0x16 [dev, action, pages], which queues one of two read-only Sony test commands (counters 0x70/1, battery voltage 0x04/3; anything else is refused) and runs it from the main loop after the connect-time colorway read, one 0x81 request at a time, never inside a USB transfer. The controller's serial number and the Edge stick modules' serials in the counters block are blanked before the app can read them, and the device-info bytes of report 0x20 are withheld. Identity [46] bit 0 announces it. Counter layout from daidr/dualsense-tester (MIT).

### Changed

- **Redrawn controller on the OLED Status screen:** the drawing is now mirror-symmetric (sticks, L2/R2 bars, L1/R1 and the d-pad / face buttons sit at mirrored positions; the face buttons were 7 px off-center against the d-pad and the right stick box 6 px further out than the left), the face buttons are rounded so they read apart from the d-pad, a stick at full tilt no longer merges into its box's frame, and **Create and Options** now show between L1 and R1 and light when pressed. On a **DualSense Edge** a strip under the d-pad and face buttons adds its four extra buttons, mirrored like the rest: Fn L / Fn R under Create / Options, the back buttons LB / RB further out under the d-pad and face buttons (filled while pressed; shown once the connect-time model read says Edge, a standard DualSense looks exactly as before). The **battery** now spans exactly the gap between the two stick boxes (outline and nub x 36..91, mirrored; was 36..90), and the charge time moved one pixel left so it mirrors the level text. A host test (`tests/host/test_oled_pad.cpp`) keeps it symmetric and the standard DualSense drawing pixel-identical.

### Fixed

- **Core1's health never reached the app:** the 0xF5 audio counters wanted 68 bytes, but both the configurator interface and the HID path answer at most 63, so the speaker-encoder failure flag and the free heap added in 0.9.4 (issue #15) were cut off. 0xF5 is now 63 bytes: the 15 counters stay where they were, [60] holds core1's flags (bit 7 set marks this layout) and [61..62] the free heap at core1 start in KiB. Older apps read the counters as before; `scripts/audio_diag.py` reads the new layout. A host test checks that no reply needs more than 63 bytes (it found 0xFE, the mic-debug frame dump, wants 82; left as is for now).

## [0.9.5-dev.5-oled-edition] - 2026-10-12

### Added

- **Per-stage timings (protocol 1.11):** the dongle times its own work: each pass of the main loop and its parts (Bluetooth, USB, audio, input reports, OLED) and, on core1, every speaker frame encoded and every mic frame decoded, keeping the average and the worst case. Read with 0xFC (63 bytes from a host that asks for them; 11 as before otherwise), reset with 0xF6 0x15; identity [29] bit 7 announces it. For the app's dashboard and for comparing builds on real hardware.
- **Host unit tests** (`tests/host/run.sh`, also in CI): calibration, stick curves (checked against the app's sample values), button remapping, the config codec, the configurator command parser (every report at every length stays inside its buffer) and the OLED transfer, built on a PC with AddressSanitizer and UndefinedBehaviorSanitizer. `tools/analyze.sh` reports firmware size, RAM use, stack depth and clang-tidy / cppcheck findings.

### Changed

- **Lighter OLED refresh:** a frame goes to the display in 129 SPI transfers instead of one per byte (~1,150), with exactly the same bytes, and an unchanged frame isn't sent at all (still refreshed every 2 s), so the main loop spends far less time on the screen.
- **The whole version on the OLED Status screen:** the title is now "DS5 B. " and the version without "-oled-edition" ("DS5 B. v0.9.5-dev.4" fits exactly; it used to be cut off after "DS5 Bridge v0.9.5-d"). A longer local build version scrolls slowly back and forth, never over the link icon. The boot splash shows the real version and board too (it said "v0.6.0" and "Pico2W").
- **Leaner speaker encoder:** libopus is built without its desktop hardening (its fortified `memcpy`/`memset` ran from flash on core1 every frame, the stall the RAM relocation exists to avoid; ~17 KB less RAM and ~13 KB less flash), and the speaker encoder runs CELT-only (`OPUS_APPLICATION_RESTRICTED_CELT`): the same packets the controller got before at these settings, from half the encoder memory (~24 KB more free heap on core1) and 4 ms sooner. `-DOPUS_ENCODER_CELT_ONLY=OFF` brings back the previous encoder mode.

## [0.9.5-dev.4-oled-edition] - 2026-10-12

### Added

- **Stick response curves (protocol 1.10):** a response curve per stick, per pairing slot, applied in the dongle to the report games receive (after calibration, so it works in every game): Linear (default), Precise, Steady, Aggressive, Digital, or Custom with four points. The tilt goes through the curve, the direction stays. Stored with the calibration (older saves read as Linear, and older firmware still reads the calibration). Read with 0xEC, set with 0xF6 0x14 (saved, or temporary for a game's profile: RAM only, ended by 0x12, a reboot or a saved set); identity [29] bit 6 announces it, [19] bit 2 says temporary curves are on.
- **Remap the DualSense Edge's Fn buttons and back buttons (LB / RB) (protocol 1.9):** four more remap entries (Fn L/R, LB/RB): each can act as any standard button, stay itself (default) or do nothing; a remapped one presses its target instead of itself. Read with 0xED, set with 0xF6 0x13 (saved or temporary, like game layouts). Older saved remaps keep working (the new entries read as "itself").

## [0.9.5-dev.3-oled-edition] - 2026-10-12

## [0.9.5-dev.2-oled-edition] - 2026-10-12

## [0.9.5-dev.1-oled-edition] - 2026-10-12

## [0.9.4-oled-edition] - 2026-10-12

### Fixed

- **No haptics and failing saves when the speaker encoder couldn't start (issue #15):** if core1 couldn't get memory for the Opus encoder at startup it returned and stopped for good, so audio frames were never encoded, haptics waited forever for speaker frames, and every flash write (which parks core1) timed out (`Dongle command 0x02 failed`). Core1 now keeps running without the encoder, haptics go out alone (the Pico W layout; the narrator still speaks), saving works, and 0xF5 reports core1's health ([15] flags: started, speaker encoder failed, mic decoder failed; [16] free heap at core1 start). The diag scripts also find a DualSense Edge dongle (054C:0DF2).

### Added

- **Temporary remaps (protocol 1.8):** 0xF6 func `0x11` applies a remap table in RAM only (a game's button layout from the app, so starting and stopping games never rewrites flash), `0x12` goes back to the saved table (as does a reboot); identity [19] bit 1 says a temporary table is active, [29] bit 4 announces the feature. A normal `0x10` set still saves and ends the temporary state.
- **Dev builds are stamped from Git:** `tools/dev_firmware.sh [--flash]` and any build without `-DVERSION` report e.g. `v0.9.3-oled-edition+3.a1b2c3d[.dirty]` (OLED, app, picotool) instead of a stale "dev" version kept in an old build folder. `tools/bootsel.py` puts the dongle into BOOTSEL over HID.

## [0.9.3-oled-edition] - 2026-10-12

### Added

- **Board name in the identity report (protocol 1.7):** identity [29] bit 3, then [30..45] the board's name as ASCII ("Pico 2 W", "Pico W"), set per build from `PICO_BOARD` (`DS5_BOARD_NAME` in CMake), so the app names the hardware without an app update for each new board.

## [0.9.2-oled-edition] - 2026-10-12

The firmware is unchanged from 0.9.0. This release fixes the app on Windows PCs where a real DualSense was plugged in by USB before: the dongle never connected, and the app now offers **Repair USB driver** (details in the app's CHANGELOG).

## [0.9.1-oled-edition] - 2026-10-11

The firmware is unchanged from 0.9.0. This release brings the app's opt-in **Development update channel**.

### Added

- **Development builds** (`vX.Y.Z-dev.N-oled-edition`): published as GitHub pre-releases and listed only in the new `latest-dev.json` feed, which the app's Development channel reads. The stable feed (`latest.json`) never lists them.

## [0.9.0-oled-edition] — 2026-10-11

### Added

- **Left and right grip haptics strength (protocol 1.6).** `haptics_gain` is now the left grip and a new `haptics_gain_right` the right one (older saved settings start with both equal, so nothing changes until you set them apart). A host settings write never changes the narrator setting. The OLED Hap Gain setting moves both; it shows L / R when they differ. Classic rumble (the vibration most games send) now follows the grip strengths too, not just HD haptics. A grip test (0xF6 0x0E) buzzes one grip at its strength for half a second.
- **Calibration in the dongle (protocol 1.5), per pairing slot.** Stick center offset, deadzone and full-tilt radius (each half-axis scaled to its own reach, so full tilt reaches both ends even when the center leans), trigger travel and gyro zero, one set per pairing slot in their own flash sector, applied to the report games receive (the live input the app reads stays raw). Untouched sticks and triggers pass straight through. The gyro zero removes only what's left after the controller's factory bias (which games already subtract). Nothing is written to the controller. Set with 0xF6 function 0x0D ['C','L',2, slot, 18-byte body], read with 0xEE ([slot] + body); identity [29] bit 1 announces it.
- **Screen mirror for the app (protocol 1.4).** A read-only vendor request (`0xEF`) returns the OLED image exactly as last sent to the panel, with the current screen, contrast and power state, so the app shows the dongle's screen pixel for pixel. Works without the OLED add-on fitted (the firmware draws the same frames either way). Announced by a new feature byte in the identity report ([29] bit 0).

### Fixed

- The OLED brightness saved in Settings now applies from the first frame (the panel started at a fixed contrast the screen mirror didn't report).

## [0.8.1-oled-edition] — 2026-10-11

### Fixed

- **Rumble no longer cancelled by the dongle's own reports.** The lightbar colour (sent ~10× a second while charging or on a non-HOST lightbar mode), volume changes, the trigger preview and the connect state now carry the game's current rumble instead of "no rumble", which could stop rumble in some games (reported in Crimson Desert) while haptics and triggers kept working. The game's rumble is forgotten on disconnect so a reconnect never resumes it.
- **Output could stay dead after a reconnect.** Packets still queued when the controller dropped are now discarded (upstream a1492fd/697ade0); before, rumble, triggers, lightbar and speaker could all stay silent until the dongle restarted.
- The controller's last input no longer lingers after it disconnects (a neutral report, upstream 8c8b527).
- Idle disconnect works with the mic on (only input reports count, upstream d7fb163).
- SetStateData: the motor power nibbles were swapped, and `UseRumbleNotHaptics2` (byte 38 bit 3, Ninja Gaiden 4) is declared (upstream 8d8255c).
- **Faster, steadier connecting.** A first-time pair opens its second Bluetooth channel as soon as the first is up instead of waiting for a later event, which could stall pairing until the watchdog retried (upstream 83b4df9); a faster interlaced page scan while no controller is connected makes a known controller reconnect quicker after PS (upstream ade9ea1; back to the normal scan once connected, so it doesn't take radio time from the audio).
- Pico W SMPS in PWM mode: no coil whine (upstream 23a55da, #207); a short delay before the boot-time USB disconnect (upstream 4f9f485).

## [0.8.0-oled-edition] — 2026-10-10

### Changed

- **Configurator: only `0xF6` runs commands.** A SET to any other configurator id (e.g. `0xF2`, `0xF4`, which are also real DualSense feature reports) no longer runs `0xF6` functions such as wipe, BOOTSEL or factory reset. While a command is pending, every other one answers `BUSY`. The `0xF2`–`0xF4` debug reports are on the HID path only in serial (debug) builds; release builds pass `0xF2`/`0xF4` through to the controller like a real DualSense.
- **The controller's serial number is not kept.** The cached reply that carries it is dropped as soon as the colorway is read, and the read only happens in builds with the configurator interface.
- A config write or factory reset from the app no longer changes the active pairing slot (factory reset used to switch to slot 0 at the next boot).

- **Releases now ship the configurator app with the firmware.** Each `vX.Y.Z-oled-edition` release has the app for Linux, Windows and macOS (with this firmware built in) plus the UF2. Release builds turn on the configurator USB interface. Built by `.github/workflows/release.yml` from one tag pushed by `tools/release.sh`; other releases (Proton builds) are no longer touched by it. The update feed (`latest.json`) is signed (`tools/sign_manifest.mjs`, the app refuses an unsigned one), every release file carries a GitHub build-provenance attestation, and a manual dry run of the release workflow builds everything without publishing. The app is tested on Linux; its Windows and macOS builds are included but untested.
- The app's update feed (`latest.json`) now lives in this repo (`tools/build_manifest.mjs`).

### Added

- **Narrator on the dongle.** Short voice lines on the controller's speaker, in 7 languages: "Connected" when the controller connects, the new pairing slot when you switch (before it drops), and a battery warning at 10 % (once per connection). They work without the app, which turns them on and sets the language (off by default). Pre-encoded Opus in flash (`src/voice_bank.bin`, ~600 KB); while a line plays it takes the place of the game's speaker audio for a second or two. Configurator protocol 1.3: feature bit `0x80`, `0xF6` functions `0x0B` (narrator, saved on its own) and `0x0C` (say a line), config byte 37 `narrator_voice`.
- **Configurator interface (build flag `ENABLE_COMPANION_VENDOR`, off by default).** A control-only vendor USB interface for the upcoming desktop configurator. Linux's `hid_playstation` leaves it alone, and Windows binds WinUSB to it with no driver install. The gamepad descriptor stays byte-identical to a real DualSense.
- **Speaker boost up to +12 dB.** The speaker level (app, OLED Settings) now goes above 0 dB, as digital gain on the game audio before encoding; anything past full scale is clipped cleanly. +12 dB was the loudest clean setting on a mastered music test with the desktop volume at 85 %. The UAC volume reported to the PC stays capped at 0 dB.
- **Controller model, colorway and player indicator (protocol 1.2).** The identity report adds which controller is connected (DualSense or Edge), its colorway code (read once per connection from the controller's factory serial with Sony's read-only test command; only the two colorway characters are kept) and the player-indicator LEDs the PC set.
- **Live input report (protocol 1.2).** `0xF0` on the configurator interface returns the controller's current input (buttons, sticks, triggers, touchpad, motion, battery) for the desktop app's live controller view.
- **Identity report 1.1.** `0xF1` also carries charging state, the controller's current lightbar color and battery level, for the desktop app's tray icon.
- **Configurator commands.** An identity report (`0xF1`) with protocol version and last-command result; switch/forget/wipe pairing slots, reboot, reboot into BOOTSEL, factory reset and trigger preset preview over `0xF6`. Saving now reports success or failure.

### Fixed

- The OLED's speaker level steps on a 5 dB grid again, so it can come back down from +12 dB to 0 dB.
- The identity report no longer shows the previous controller's model, battery or input for the first moments after a different controller connects.
- An empty USB output transfer is ignored instead of re-sending stale data to the controller.

- **Host config changes now show on the dongle without a reboot.** Lightbar mode and favourites, and OLED brightness, were only read at boot; a dongle-side Settings save could also write its stale snapshot over changes made from the PC.

---

## [0.7.0-oled-edition] — 2026-10-10

> **After updating, re-pair your controller(s)** (hold Create + PS). The config, pairing-slot and remap flash sectors moved (see Fixed); saved settings are migrated automatically, but pairing slots and button remaps start fresh.

Headline: **the controller speaker is clean over the dongle.** The residual crackle left after the 0.6.x RX-buffer fix traced to core1 missing its Opus-encode deadline: libopus ran from flash, and core0's BT/USB/OLED code kept evicting the shared XIP cache, so ~7 % of 10.7 ms speaker chunks were dropped (measured with the new `Drop` diagnostic row). This release ports upstream awalol's audio-path work (RAM-resident audio, packed `0x39` audio reports, core1 mic decode) and keeps the OLED Edition's own additions on top. A/B'd by ear against upstream's current build on the same controller.

### Fixed

- **Speaker crackle.** Core1's audio path now runs from RAM: libopus `.text`/`.rodata`, the two per-frame `WDL_Resampler` methods, `core1_entry` and its speaker/mic routines, the inter-core queue ops, and RAM `memcpy`/`memset`/`memmove` (upstream Phases A.1–A.3, B.4, B.5; `cmake/relocate_to_ram.cmake`, `src/ram_mem.c`). ~380 KB of 520 KB RAM in use; clock unchanged at 320 MHz.
- **Speaker no longer pinned at full amp volume.** Every audio frame forced the DS5 amp to `VolumeSpeaker=0x64` regardless of the host slider. The host's UAC1 speaker volume now drives the amp (0 dB → 0x64 … −100 dB → 0), as upstream (`aa5e012`).
- **Mic stutter with the mic on (#13).** Mic Opus decode moved from core0's USB/BT pump to core1. Mic PCM now goes to USB in 1 ms slices as the IN FIFO frees up, following the host clock — the old 1920-byte frame writes never fit the ~784-byte FIFO and were silently truncated. The mic only streams while the host has the mic interface open (upstream `370032e`, `8d25a38`). Packet-loss concealment (Opus PLC) is kept and now runs on core1.
- **Constant trigger buzz (#11).** Host output reports are forwarded to the controller as-is, with the host's own allow bits, instead of a latched copy of trigger state re-sent at the audio rate.
- **Saving settings during audio could crash the dongle.** Config, remap and slot flash writes now park core1 via `flash_safe_execute()` (upstream `6a52b5e`); BTstack's link-key storage gets the same protection. Required now that core1's audio path runs from RAM: without it, core1 died on the first flash write after pairing.
- **Flash sectors overlapped Bluetooth's link-key storage.** On RP2350 BTstack keeps pairing keys in the two sectors below the last one, exactly where the pairing slots and button remap lived, so each side overwrote the other (flaky pairing, BTstack rewriting its storage at every boot). Config, slots and remap now sit below BTstack's bank (`src/flash_layout.h`), as upstream did for its config (#244). Saved config is migrated from the old location once. Flash writes made before core1 starts no longer get silently refused.
- **Lightbar stayed on the player indicator after connecting.** The controller ignores the startup state sent while it is still answering the dongle's feature requests; the state is now sent again once the host has enumerated the dongle.

### Changed

- **Audio goes out as upstream's packed `0x39` report** — two haptic + two speaker frames per BT packet, half the packet rate of one `0x36` per frame, with no controller state inside (upstream `8eb8612`). Controller state reaches the DS5 as `0x31` output reports (every host report, forwarded immediately), and volume / mic-stream changes go out as one-off reports. The OLED lightbar now pushes its color during audio too.
- **Audio Auto Haptics defaults to Off.** In Fallback mode the actuators followed any speaker audio when a game sent no haptics, so music and desktop sound made the controller vibrate constantly. Haptics now come only from the game; Fallback / Mix / Replace stay available in the OLED Settings menu. Existing saved settings are kept — set `AutoHap` to Off on the OLED if yours is on Fallback.
- Haptics gain is applied after the 48 kHz → 3 kHz resampler, as upstream (`a55fd46`).
- **Haptics gain now goes up to 6.0** (was 2.0), in 0.5 steps on the OLED `Gain` item, for when HD haptics feel weaker than wired.

### Known issues

- Saving a setting while audio is playing causes one short pop: core1 is paused for the flash erase and one 10 ms audio frame is lost. (Before this release, saving during audio could crash the dongle.)
- After the controller stops charging, the lightbar keeps the last amber frame of the charging pulse until a lightbar mode is chosen or the game sets a color.

### Added

- **Audio pipeline diagnostics over USB:** new `0xF5` feature report (USB-in / BT-out rates, drops, core1 liveness, queue counts, mic frames, flash writes / failures, last host feature report), read with `scripts/audio_diag.py` (one snapshot, or `scripts/audio_diag.py 5` for rates over 5 s). The Diagnostics screen gains matching `c1` and `raw/hap` rows.
- **`Drop r/e/h` row on the OLED Diagnostics screen** — audio chunks dropped because core1 fell behind (`r`), because Bluetooth fell behind (`e`), or while a haptic frame waited for its speaker pair (`h`). Replaces the `trig fold` row, which no longer applies.

---

## [0.6.12-oled-edition] — 2026-06-07

> **Supersedes the withdrawn v0.6.11.** v0.6.11 bundled the two OLED quality-of-life features below with two regressions (constant haptics, issue #11; an audio retiming change, issue #12) and is not recommended. v0.6.12 is built on the verified-working native-trigger firmware and folds in **only** the two separable good features — `CtrlWake` and brightness persistence — leaving the trigger and audio code paths byte-identical to the tested build. The v0.6.11 regression changes (the `state_mgr.cpp` trigger-FFB allow-bit mirror and the `audio.cpp` resampler retiming) are intentionally **not** carried over.

Headline: **native DualSense adaptive triggers now fire in real PC games on Linux/Proton — through the dongle, 1:1 with a wired controller.** For weeks the triggers only ever worked in the on-dongle OLED self-test, never in a game: the dongle was *recognised*, but games fell back to a generic/Xbox pad and never sent trigger effects. The root cause was three ways the dongle's USB presentation differed from genuine Sony hardware — each one accepted by Linux's `hid_playstation` (which only checks size + CRC) but **rejected by a game's native DualSense detection, which validates the actual content**. Closing all three makes the dongle byte-for-byte indistinguishable from a real DS5 to the game.

**Host-side recipe (required alongside this firmware):** run the game on a Proton that carries the Wine `winebus.sys` **#9034** fix (Wine 11 / current Proton-GE — the bug suppresses the SDL gamepad device when a hidraw device exists for the same VID/PID, so the pad shows up everywhere *except* in-game) and **disable Steam Input** (native path). **No launch option is needed** — Wine 11 enables the hidraw native path by default. Works on **both Steam and Heroic** (on Heroic, fully quit Steam so it can't grab the pad, and keep any global `PROTON_PREFER_SDL` off). The game must natively support DualSense — XInput-only titles give rumble but no adaptive triggers. With a real DS5 this "just works"; the firmware changes below make the dongle match.

### Added

- **Native adaptive triggers & haptics in games on Linux/Proton, through the dongle.** Games with native DualSense support (Cyberpunk 2077, etc.) now drive the controller's adaptive triggers via the dongle, identical to a directly-wired DualSense — verified 1:1 by A/B against the same controller plugged in over USB-C. No Steam Input, no per-game hacks beyond the host recipe above. The firmware already proxies the host's trigger output reports to the controller (unchanged); the missing piece was getting games to *recognise* the dongle as a genuine DS5 in the first place (below).
- **`CtrlWake` setting — let the OLED sleep while you play.** New Settings toggle (default **on**, preserving the old behaviour). With it **off**, controller input no longer keeps the panel awake — only the OLED's own KEY0/KEY1 do — so the auto-dim / auto-off timers actually count down during gameplay and the screen can sleep while the controller is in active use. (folded from v0.6.11; issues #8/#9)
- **OLED brightness now persists across a power cycle.** The KEY1-long-press brightness choice is saved to config and restored on boot, instead of resetting to full every power-on. (folded from v0.6.11; issue #9)

### Changed

- **The DualSense HID report descriptor is now byte-identical to a real DS5 (289 bytes, was 321).** The OLED Edition declared four extra feature reports — `0xF6`–`0xF9`, the WebHID config/remap IDs — inside the gamepad collection, making the descriptor 32 bytes longer than genuine hardware. Games' native DualSense parser rejects that mismatch and falls back to a generic pad (no triggers); `hid_playstation` didn't care, which is why the OLED self-test always worked but games never did. The four declarations are removed (plus the runtime `wDescriptorLength` patch that overrode the static array, `0x41`→`0x21`). The firmware **still handles** `0xF6`–`0xF9`; they're simply undeclared now and work over Linux `hidraw` exactly like the existing `0xFD` diagnostic report.
- **Feature reports `0x09` (pairing), `0x20` (firmware) and `0x05` (calibration) now return the controller's real cached data, not zeros.** The earlier native-recognition fix answered these with zeros + a valid CRC — enough for `hid_playstation` to bind, but games validate the *content*: Cyberpunk GET-read `0x20`/`0x09` ~156× in a retry storm rejecting the zeros, never completed the DualSense handshake, and showed no controller. The dongle already fetches and caches the genuine reports from the connected controller over BT (`init_feature()`); `tud_hid_get_report_cb` now serves that cache (real firmware string / pairing / calibration), keeping the CRC-valid synthetic stub only as a fallback for the USB-enumeration probe before the BT link is up (so `hid_playstation` still binds then). Builds on the `hid_playstation` binding fix and the serial-=-MAC identity fix.

### Known tradeoff

- **The browser (WebHID) Config and Remap tabs no longer reach the dongle.** They drove config over reports `0xF6`/`0xF7`, which are no longer *declared* in the HID descriptor — and WebHID refuses undeclared report IDs (declaring them is exactly what broke game triggers). Mitigations, no firmware change needed: **on-dongle OLED config still works**, and because undeclared IDs are fine over Linux `hidraw`, a small `hidraw` CLI/script can read & write all of `0xF6`–`0xF9` (the same mechanism `scripts/mic_diag.sh` uses for `0xFD`). Restoring the *browser* tool would require moving the custom reports into a separate vendor HID collection — which risks the descriptor diverging from a real DS5 again, re-breaking triggers, so it's deliberately not done here.

---

## [0.6.10-oled-edition] — 2026-05-25

Headline: the **Gyro Tilt screen** is now actually usable — it applies the controller's per-unit factory **IMU calibration**, the dot **centres when the controller lies flat**, and tilt **tracks the direction** you move it. Also adds an **L3 / R3 stick-click indicator** on the Status screen and makes the **charge-ETA** robust so it no longer over-reports off a single slow charge step. Everything here is on-dongle display only — **what games receive is unchanged** (the full gyro/accel stream is still forwarded byte-for-byte). UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.10-oled-edition) (built by `.github/workflows/release.yml`).

### Added

- **L3 / R3 click indicator on the OLED Status screen.** Clicking a stick in now flashes its analog-stick box inverse (white box, black dot) for as long as it's held — previously the stick clicks had no on-screen feedback. Mirrored in the web config tool's OLED Preview.

### Changed

- **Gyro Tilt screen reworked: per-unit IMU calibration, a tilt dot that centres when flat, and intuitive direction.** Three things, all display-only — the host input report (all gyro + accel axes) is still forwarded byte-for-byte, so in-game motion is unaffected:
  - **Calibration.** The DualSense ships factory gyro/accel bias + sensitivity in feature report `0x05` (which the dongle already fetches and caches at connect). Previously the tilt visuals used raw accel counts; now the cached `0x05` is parsed once per connection (re-read per controller, so it stays correct across the 4 pairing slots) and applied as `(raw − bias) × sensitivity`, keeping the same ±8192 ≈ 1 g scale. A bad/short read is rejected (same sanity gate SDL uses) and it falls back to raw — no regression when calibration is unavailable. The tilt→RGB lightbar mode uses the corrected accel too. Parse/apply mirror SDL's `SDL_hidapi_ps5.c` (zlib-licensed; credit).
  - **Centred when flat.** The dot is now driven by the X (roll) and **Z** (pitch) axes — the two that read ~0 when the controller lies flat — instead of X/Y. Gravity rests on Y when flat, so the old Y mapping pegged the dot to the bottom edge at rest; it now sits centred.
  - **Direction follows the controller.** Both axes are negated so tilting left moves the dot left and tilting forward moves it up, instead of mirrored.
  - The dot centring + direction are mirrored in the web config tool's OLED Preview (its mock IMU now also rests gravity on Y to match real hardware).

### Fixed

- **Charge-ETA no longer balloons off a single slow 10% step.** The Status-screen `~Nm` charge estimate timed each 10% battery step and projected the rest, but one anomalously slow step (e.g. ~47 min — observed reading `~222m` at 70% on the dock) used to drag the whole projection up because the rate was a mean over only 3 steps. Each timed step's bulk-equivalent is now clamped to a 30-min ceiling and the rate is taken as the **median** over the last 5 steps, so a single under-load/anomalous reading can't dominate. Mirrored in the web OLED Preview emulator.

---

## [0.6.9-oled-edition] — 2026-05-24

Headline feature: **on-dongle button remapping** — reassign any of the 16 digital controls, stored on the dongle so it works in every game and on every OS with no host-side software, edited visually in the web config tool's new **Remap** tab (a click-the-controller diagram built on Zacksly's CC BY 3.0 DualSense art). Also ships **packet-loss concealment** for the BT microphone. UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.9-oled-edition) (built by `.github/workflows/release.yml`); this is the first release without the debug UF2 as a download.

### Added

- **Button remapping.** Any of the 16 digital controls (face buttons, D-pad, shoulders/triggers, stick clicks, Create/Options) can be remapped to any other — stored on the dongle, applied transparently before the host sees the report, so it works on every OS and every game with no host-side software. The remap table lives in its own dedicated flash sector (`PICO_FLASH_SIZE_BYTES - 3·FLASH_SECTOR_SIZE`, magic `DS5\x03`, below the slots sector) and survives reboot; identity (no remap) is the default. Multiple sources mapping to one target OR together (analog L2/R2 take the max); a source can be set to *disabled* (`0xFF`). The remap acts on the **outgoing host report copy only** — the raw input the OLED screens and the PS+Mute reboot combo read is untouched. Edited over the existing `0xF6`/`0xF7` vendor reports with a hardened `RM`+version frame (**no HID-descriptor change**, so Windows enumeration is unaffected) and a revision counter the host polls to confirm a write landed. New `src/remap.{h,cpp}`; apply logic + button set ported from [SundayMoments/DS5_Bridge](https://github.com/SundayMoments/DS5_Bridge) (credit). Dev helper `scripts/remap_test.py` exercises the path over `/dev/hidraw` without the web tool.

### Changed

- **BT microphone now has packet-loss concealment (PLC).** The mic decode path gained a small decoded-frame jitter buffer (8 frames) drained at a steady 10 ms playout cadence: bursty BT delivery is smoothed, and a dropped mic frame during an active session is concealed with an Opus PLC frame (`opus_decode(decoder, NULL, 0, …)`) instead of leaving a hole the host hears as a click/dropout. Playout pre-buffers 3 frames and stops after 300 ms of no real frames (so it never emits comfort noise when the mic is idle). A new **`Mic PLC:`** counter on the Diagnostics screen climbs only when concealment fires — effectively a live BT link-quality gauge. Verified: forced BT loss kept the captured audio gap-free (longest zero-run ~0 ms) while the counter climbed. Design ported from [SundayMoments/DS5_Bridge](https://github.com/SundayMoments/DS5_Bridge) (credit). Adds ~30 ms mic latency (the pre-buffer).

### Companion web tool

- **Visual button-remapping editor (new Remap tab).** `DS5Dongle-OLED-Config-Web` gains a dedicated **Remap** tab built on the new firmware remap protocol: click a button on a live, theme-aware DualSense diagram to reassign it, with the shoulders/triggers (L1/L2/R1/R2) floated to the corners as labeled glyphs + leader lines (they have no target in a front view). Remapped/selected buttons glow; a collapsible full dropdown list is kept as a fallback. Reads the remap block appended to the `0xF7` config response and writes over `0xF6` (func `0x10`), independent of `Config_body`. Controller outline + button glyphs are [Zacksly's "PS5 Button Icons and Controls"](https://zacksly.itch.io/ps5-button-icons-and-controls) (CC BY 3.0, recolored to `currentColor` and cropped), credited in the footer, each asset file, and a bundled license. Strings translated across all 7 locales.

---

## [0.6.8-oled-edition] — 2026-05-24

Two big items: **DualSense microphone over Bluetooth** (long believed impossible — turned out to be a single enable bit; credit [awalol](https://github.com/awalol/DS5Dongle) upstream) and a **USB 3.0 connection-interference watchdog**. UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.8-oled-edition) (built by `.github/workflows/release.yml`). The companion `DS5Dongle-OLED-Config-Web` config tool gains a **BT microphone** toggle.

### Added

- **DualSense microphone over Bluetooth.** The controller's built-in mic now works over the dongle's BT pairing — decoded from the DS5's Opus stream and presented to the host as the standard DualSense USB capture device, usable by any app (Discord, OBS, in-game voice). This fork had previously documented BT mic as a hard Sony-firmware limitation (likely encrypted); that conclusion was **wrong** — it hinged on a single enable bit (`pkt[4]` bit 0 in the outbound `0x36` audio report). Credit to **[awalol](https://github.com/awalol/DS5Dongle)** (upstream) for identifying it. The DS5 streams mic as 71-byte Opus packets tagged in `0x31` reports (`(data[2]>>1)&1`); `src/audio.cpp` decodes mono→stereo to the UAC1 endpoint. **Always-on:** the enable is sticky once streaming, so a control-only `0x36` keep-alive asserts it at ~4 Hz only until frames arrive, then backs off — mic works with no game audio, at minimal BT traffic. **Toggle:** new `bt_mic_enable` config field (default on; off saves DS5 battery since always-on keeps its audio subsystem awake) — OLED **Settings → BT Mic** and the web config tool's **BT microphone** switch. `BLUETOOTH_AUDIO_NOTES.md` rewritten from "dead end" to the working mechanism; README gains a user-facing **"DualSense Microphone over Bluetooth"** section.

### Fixed

- **Connection no longer hangs permanently on the amber lightbar (USB 3.0 interference recovery).** Users reported the DualSense getting stuck mid-connect (solid amber/yellow, never enumerates) on USB 3.0 host ports while USB 2.0 worked — caused by USB 3.0's broadband ~2.4 GHz RF noise desensitizing the CYW43 Bluetooth radio. The firmware's connection flow had dead-end states (ACL-fail and auth-fail re-inquiry were commented out; the controller-type feature-packet wait had no timeout), so a single lost packet stalled forever until a replug. Added a **connection-attempt watchdog** (`src/bt.cpp`): a 10 s timeout armed when a connection commits to a device and cleared when it reaches USB enumeration; on expiry it tears down via the existing `HCI_EVENT_DISCONNECTION_COMPLETE` path and restarts inquiry, so a stalled connect auto-retries instead of hanging. Re-enabled the ACL-fail / create-connection-reject / auth-fail recovery paths for faster recovery when the controller *does* report a failure. The watchdog is inert during a healthy established session (no effect on normal play, slot-switching, or idle-disconnect). Helps any marginal-RF setup, not just USB 3.0.

### Documentation

- New README section **"USB 3.0 ports & Bluetooth interference"** + a Known Issues bullet: explains the 2.4 GHz RFI cause (referencing Intel's white paper) and lists mitigations (USB 2.0 port, short USB 2.0 extension cable, powered USB 2.0 hub, ferrite bead, distance/line-of-sight).

---

## [0.6.7-oled-edition] — 2026-05-23

UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.7-oled-edition) (built by `.github/workflows/release.yml`).

### Changed

- **Charge ETA now shows a provisional estimate immediately on plug-in.** Instead of sitting on `~--m` for the ~15-20 min until the first 10% step is timed, the Status screen shows a default-rate estimate `~Nm?` (the trailing `?` marks it provisional) the moment charging starts. The `?` drops and the number switches to the measured rate once a clean 10% step completes. Default is ~15 min per 10% step (`kDefaultStepUs`), taper-weighted exactly like the measured path, so the provisional figure is in the right ballpark and self-corrects.

### Companion web tool

- `DS5Dongle-OLED-Config-Web` gains **lightbar controls** (mode dropdown + four favorite-color pickers) in the config view, the provisional charge-ETA token in the OLED preview to match this firmware, and translations for two preview notes that were English-only. Build housekeeping: `tsconfig.tsbuildinfo` is no longer tracked.

---

## [0.6.6-oled-edition] — 2026-05-23

Community-issue follow-ups: configurable OLED idle-ladder thresholds (#5) and a diagnostic counter clarifying the trigger-flow numbers (#6). UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.6-oled-edition) (built by `.github/workflows/release.yml`). The companion `DS5Dongle-OLED-Config-Web` config tool gains matching screen-timeout controls and is synced to the v0.6.5+ `Config_body` layout (fixes a latent issue where saving via the old web tool would zero the lightbar fields).

### Added

- **Configurable OLED idle-ladder thresholds (issue #5, requested by @TerryFrench).** The dim and off tiers are no longer hardcoded at 2 / 15 min — two new `Config_body` fields `screen_dim_timeout` / `screen_off_timeout` (minutes, `0 = that tier disabled`, range `[0,250]`) are editable on the Settings screen (`ScrDim`/`ScrOff`) and persist to flash. Defaults preserve the previous 2 / 15 ladder; on upgrade the unset fields read as those defaults via the `config_valid()` clamp. The idle timer moved from `time_us_32()` to 64-bit µs so the full 250-min range is representable without the ~71-min wrap. Power users with always-on dongles can bias shorter; status-watchers can bias longer or set `0` to keep a tier lit.
- **`trig fold` counter on the Diagnostics screen (issue #6).** Counts trigger-bearing `0x02` host reports that arrived while the speaker stream was active and were therefore folded into the `0x36` audio frames (via `state[]`) instead of sent as a standalone `0x31`. Makes `trig_allow == to_bt(trig) + fold` visible, confirming the apparent `trig`/`tx` gap is audio-path folding, not dropped trigger reports.

---

## [0.6.5-oled-edition] — 2026-05-23

Charging UX (Status-screen battery ETA + amber lightbar pulse), persistent and screen-sticky lightbar control, and a charging-aware idle power ladder. UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.5-oled-edition) (built by `.github/workflows/release.yml`).

### Added

- **Charge ETA on the OLED Status screen.** While the DualSense is charging, the battery line shows an estimated time-to-full (`~43m`) to the right of the battery icon. The DS5 only reports battery in 10 % steps over BT (`interrupt_in_data[52]` low nibble, 0–10; high nibble is power-state, 1 = charging), so a smooth countdown is impossible — instead `sample_charge_eta()` times how long each 10 % step takes and extrapolates the remaining steps. It shows `~--m` while calibrating (the first estimate can't appear until one full step has been timed, ~15–20 min after plug-in), then refines on each subsequent notch. The partial step in progress at plug-in is discarded so the first estimate isn't skewed by a half-measured step; a 3-entry moving average smooths the rest. **Li-ion taper correction:** a flat "time-per-step × steps-left" runs optimistic in the constant-voltage tail, so each measured step is normalised to a bulk-equivalent duration (divide out a per-step weight: 1.0× in the bulk region, 1.5× for 80→90 %, 2.2× for 90→100 %) and the remaining steps are re-weighted — keeping the estimate consistent whether the user plugs in near-empty or near-full. Sampled once per frame from `oled_loop` ahead of the idle power-ladder early-returns, so step timing stays correct even while the panel is dimmed/off or the user is on another screen.
- **Lightbar settings persist across reboot and stick across every screen.** The selected lightbar mode and the four favorite colors are now saved to the config flash sector (new `Config_body` fields `lightbar_mode` + `lb_fav_{r,g,b}[4]`), so a chosen mode/color survives a power cycle. A new **HOST** mode (the default) hands the LED back to the host/game so the dongle doesn't hijack player-indicator LEDs out of the box; on upgrade from ≤0.6.4 the unset field reads as HOST, preserving prior behavior. Mode/favorite edits made on the Lightbar screen are batched into a single flash write when you navigate away (tracked by a dirty flag) to spare flash endurance.
- **Lightbar pulses amber-orange while charging.** A slow ~4.6 s breathing pulse (base `(255,100,0)`, sine-enveloped from dim to bright via the existing 32-step LUT) shows charging at a glance from any screen. Implemented in the unified `lightbar_service()` (below) as the top-priority owner of the LED, so it overrides the selected mode while charging and reverts to it when unplugged.

### Changed

- **The OLED no longer fully sleeps while the controller is charging.** The idle power ladder is capped at the Dim tier (the low-power breathing dot) instead of advancing to full Off (`cmd(0xAE)`) when `g_charge_eta.charging` is true. The charge-ETA tracker already runs while the panel is off, but users were unplugging the controller to "wake" the dongle — which reset the ETA calibration and restarted the wait-for-the-next-10%-notch. Capping at the dot tier (which draws ~no current) removes the reason to unplug. Normal Active→Dim→Off behavior resumes once charging stops.
- **A single `lightbar_service()` now owns the controller LED, every frame, on every screen.** Previously the OLED only drove the lightbar via a transient `0x31` packet sent from inside `render_screen_lightbar()` — so the color was only asserted while that screen was open. The service (run from `oled_loop` ahead of the power-ladder early-returns) instead writes the chosen color into the persistent `state[]` block (`SetStateData` `LedRed/Green/Blue`, via new `state_set_led()`), so it rides every outbound host/audio packet, and also actively pushes a `0x31` when audio is idle so animations keep moving. A new `g_lightbar_override` flag gates `state_update()` so the host's `AllowLedColor` writes can't stomp a firmware-chosen mode. During audio the active `0x31` push is suppressed — the `0x36` frames already carry `state[]`'s LED, and slipping a `0x31` between them would intrude on the load-bearing audio path.

### Fixed

- **OLED idle dim/dot tier now actually engages while a controller is connected.** The activity detector hashed `interrupt_in_data[0..9]` with an exact compare, but the analog sticks jitter by ±1 LSB at rest, so the hash changed every few frames and reset the idle timer — meaning the breathing-dot/dim tier only ever kicked in when no controller was paired. Now it mirrors `bt.cpp`'s inactivity heuristic: the stick bytes' rest band `[120,140]` is collapsed to a constant and the volatile counter byte (`idata[6]`) is skipped, so a resting controller reads as idle. Confirmed against a live `/dev/hidraw` capture (only the left-stick X byte was flickering 129↔128).
- **Lightbar no longer reverts the instant you leave the Lightbar screen.** Root cause: the OLED's `send_lightbar_color()` wrote a one-off `0x31` packet and never touched the persistent `state[]` block, while the host's `0x02` output reports, every audio frame, and reconnect all re-stamp `state[]` (incl. the LED) into the controller. Off the Lightbar screen the OLED stopped pushing, so the next `state[]`-based packet overwrote the color — which is why saved favorites and animated modes (Rainbow/Breathing/Fade) never "stuck." Now that the lightbar is owned through `state[]` with a host override gate (see Changed), the selected mode holds across screens and through active gameplay/audio.

---

## [0.6.4-oled-edition] — 2026-05-19

Trigger-flow diagnostics (in response to issue #3) + the OLED idle power ladder. UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.4-oled-edition) (built by `.github/workflows/release.yml`).

### Added

- **OLED idle power ladder.** Replaces the single-tier 5-min auto-dim with a three-stage state machine: at 2 min idle the panel wipes black and a 2×2 "breathing dot" (1 s on / 1 s off) walks through 8 evenly-spaced positions every 30 s; at 15 min idle the SH1107 is sent `cmd(0xAE)` (display off) entirely. Wakes instantly on KEY0/KEY1, controller pair (BT-connect rising edge), or any input-report change. Why this shape: on the Waveshare panel, bench-testing `kDimContrast = 0x10` and `0x02` both produced only ~10 % perceptual reduction (SH1107's contrast register vs apparent brightness is heavily non-linear on this hardware), so the only reliable per-pixel dim available is *rendering fewer pixels*. The breathing dot lights ~4 of 8 192 pixels half the time — roughly a 1 000× drop in cumulative current — while still indicating "the dongle is alive," and the rotating position spreads OLED wear across the panel.
- **Trigger-flow diagnostic counters on the Diagnostics screen.** `host02` (total `0x02` HID OUT reports from host) / `trig` (those where the host set `AllowRight|LeftTriggerFFB` in `valid_flag0`) / `tx` (forwarded as BT `0x31` sub-`0x10`). Added in response to issue #3 ("trigger tension missing in Death Stranding 2"). Lets the user triage in one game session whether the dongle, the host driver, or the controller is the source of the missing adaptive-trigger effect — without a UART or BT sniffer.
- **Diagnostics screen now scrolls with the controller D-pad.** Refactored to a row-list (10 rows currently: Uptime / BT state / host02 / trig+tx / BT31 in/s / USB aud/s / BT32 out/s / Mic in/s / Mic dec=&w= / Mic prefix). 5 rows visible at a time; ▲/▼ glyphs at the right edge mark "more above/below." Read-only — no cursor, unlike Settings, since there's nothing to select.
- **Host-side trigger-flow triage via `scripts/mic_diag.sh bt-trace`.** The firmware's `0xFD` vendor feature report grew a second section (bytes 32–43) with the trigger counters; `bt-trace`'s Python decoder now reads them and prints a one-line verdict — "host driver isn't setting Allow*TriggerFFB" / "trigger Allow bits set but speaker path stole the BT pipe" / "full chain reached the controller". Lets the user diagnose issue #3 without a UART cable or OLED-relay-per-flash.
- **`README.md` "Diagnostics & debug tooling" section** documents `scripts/mic_diag.sh` and its subcommands. The script existed but was only mentioned inside `BLUETOOTH_AUDIO_NOTES.md` — invisible to anyone who hadn't already read the parked-mic notes.

### Changed

- **`flush_fb()` split.** Internal refactor: `flush_fb_raw()` writes just the framebuffer; `flush_fb()` is now `draw_button_chrome() + flush_fb_raw()`. Lets the dim-tier renderer push the breathing dot without the K0/K1 chrome arrows (no navigation target while the panel is asleep).
- **Diagnostics row order re-prioritized.** The first 5 rows (always visible without scrolling) cover the most common triage path: Uptime / BT state / `host02` / `trig`+`tx` / `BT31 in/s`. Audio + parked-mic-investigation counters live below the fold.

---

## [0.6.3-oled-edition] — 2026-05-18

Small follow-up to v0.6.2. UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.3-oled-edition) (built by `.github/workflows/release.yml`).

### Fixed

- **OLED Status header was stuck on `"DS5 Bridge v0.6.0"`.** The string was hardcoded in `src/oled.cpp` and never got bumped per release, so v0.6.1 and v0.6.2 both shipped with stale text on the Status screen. Now driven by a compile-time `FIRMWARE_VERSION` macro set from `CMakeLists.txt`'s `${VERSION}` (which `release.yml` already passes as `-DVERSION="$FIRMWARE_VERSION"`). Single source of truth: the release tag. Local builds without `-DVERSION` show `"dev"` so an untagged build is obvious at a glance.
- **Web preview's Status header had the same bug.** `src/oled/screens.ts` hardcoded `"v0.5.4"`. Now reads `firmware-latest.json` (already CI-bundled from the GitHub API) at runtime in `OledEmulator.tsx` and writes the short tag (suffix `-oled-edition` stripped) into `state.firmwareVersionLabel`, which `renderStatus()` consumes.

### Documentation

- New `CLAUDE.md` "Versioning — single source of truth" section documents the release ritual (CHANGELOG bump → tag → push → `gh release create`) and the single-source-of-truth flow from tag → CMake → C++ macro → web `firmware-latest.json`. Includes a note about the still-pending `WEB_REPO_DISPATCH_PAT` secret on the firmware repo.

---

## [0.6.2-oled-edition] — 2026-05-18

OLED button-model + visual chrome refactor on top of v0.6.1. UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.2-oled-edition) (built by `.github/workflows/release.yml`).

### Changed (button model)

- **KEY0 / KEY1 are now strictly navigation on every screen.** KEY0 short-press = next screen, KEY1 short-press = previous screen. KEY1 long-press still cycles OLED brightness (unchanged). The old contextual K1=cycle behavior on Trigger Test (cycle trigger preset) and Lightbar (cycle lightbar mode) moved to **DualSense controller buttons** — Triangle on Trigger Test, R1 on Lightbar. Source of "the Mode label didn't change when I clicked K1" confusion eliminated.
- **KEY0 double-click reboot → KEY0 + KEY1 simultaneous hold (≥ 1 s).** Rapid forward-navigation kept tripping the double-click timer by accident, soft-rebooting the dongle mid-session. The new two-button chord can't be fat-fingered. `kDoubleClickUs` + `key0_pending_single` state removed; new `chord_held_since_us` + `kChordHoldUs = 1 s`. DS5 PS+Mute hold-2 s remains the headless backup.
- **Per-screen contextual actions on the controller** mirror the existing Slots / Settings conventions (where Triangle has always meant "commit / switch / save"):
  - **Trigger Test** — △ rising edge cycles `trigger_preset` and re-applies via `send_trigger_effect()`.
  - **Lightbar** — R1 rising edge cycles `lb_mode`. (Triangle stays as "save current RGB to favorite slot 0" — the existing favorite-save UX.)

### Changed (visual chrome)

- **Arrow chrome on the left edge of every screen.** `flush_fb()` now paints `>` at `(0, 8)` and `<` at `(0, 49)` so the on-screen labels physically pair with the KEY0 (top) and KEY1 (bottom) buttons. The horizontal `"K0=next K1=back"` footer at y=56 is removed from all 11 screens. Trigger Test footer = `"Tri=cycle"`; Lightbar footer = `"R1=mode"`; Slots and Settings keep their existing contextual hints (`"Tri=switch Sq hold=wipe"`, `"DP nav/adj Tri=save"`). New `kContentX = 6` shifts every screen's content right by 6 px to clear the chrome strip; rectangles, sticks, and the L1/L2 column on Status all repositioned to avoid the chrome `<` glyph painting inside the live left-stick area.

### Added (web preview parity)

- **`src/protocol/ds5BridgeHid.ts` `sendTriggerPreset(preset)`** — builds the DS5 SetStateData payload byte-for-byte from `src/oled.cpp send_trigger_effect()` and pushes via `device.sendReport(0x02, ...)`. The dongle relays it over BT to the paired controller, so cycling Trigger Test in the web preview actually drives the real adaptive triggers.
- **Web preview mirrors the firmware refactor.** `key1Action()` collapsed to back-nav-only. New rising-edge handlers in `OledEmulator.tsx` detect Triangle / R1 / D-pad from the live controller's input report and dispatch to the appropriate per-screen action. `drawButtonChrome(fb)` paints the `>` / `<` arrows after every render. `flush()` accepts an optional tint color: Slots / Diagnostics / CPU/Clock render in **orange** (`#f59e0b`) when a controller is connected — Chrome WebHID can't expose those reports on a stock DualSense descriptor, so the orange tint + an explanatory paragraph below the canvas flag the values as mock. KEY0/KEY1 buttons in the UI moved to sit visually next to the rendered Pico-OLED-1.3, mirroring the physical board.
- **Settings cursor on the web** — new `settingsSel` state, `>` cursor mark on the selected row; D-pad up/down on the connected controller moves the cursor (web-preview-only — actual edits + save happen via the dedicated Config tab on the website).
- **Mock-data temperature tweak** — web Preview's CPU/Clock screen no longer drifts 41–47 °C; jitter is now ±0.4 °C around 33.6 °C (realistic Pico 2 W idle).

### Documentation

- **README "Web Config Tool" section** added near the top, linking https://marcelinevpq.github.io/DS5Dongle-OLED-Config-Web/#config and explaining the three tabs (Flash / Config / OLED Preview). Includes a BOOTSEL mode primer for first-time flashers.
- **OLED Display Add-on section rewritten.** Screen count 10 → 11 (CPU/Clock added). Cycle order updated. New "Button reference" table covers the strict K0/K1 nav, K1 long-press brightness, and K0+K1 chord reboot. ASCII mockups dropped in favor of consistent web-preview screenshots under `assets/oled/`.
- **Performance / Overclocking section reworded** to lead with "you don't need to do anything — the overclock is baked into the firmware". The "raise voltage / lower clock if it fails to boot" line is scoped to users compiling from source.

---

## [0.6.1-oled-edition] — 2026-05-18

Tagged release of the v0.6.0-oled-edition follow-up. UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.1-oled-edition) (built by `.github/workflows/release.yml`).

### Added

- **CPU / Clock diagnostics screen** (`kScreenCpu`, inserted between Diagnostics and BT Signal in the K0 cycle). Shows the configured system clock (`SYS_CLOCK_KHZ` — the overclock target), the *actually running* `clk_sys` measured live by the RP2350 on-chip frequency counter against the crystal reference, the core voltage read back from the regulator (`vreg_get_voltage()`, not the compile-time constant), and the RP2350 on-die temperature (ADC input 4). Pure read-only instrumentation; one-time ADC bring-up and no other code path uses the ADC, so it is conflict-free. `render_screen_cpu()` is `noinline` like the other render functions (Thumb literal-pool reach). Adds `hardware_adc` to `target_link_libraries`. The frequency-counter measurement (a multi-ms busy-wait) runs **once on screen entry** and is cached — `clk_sys` is fixed at boot, so only the temperature refreshes per frame, avoiding a per-frame BT/audio hitch while the screen is visible. `oled_loop()` gained a generic `screen_entered` flag for this. Hardware-verified on Pico 2 W + OLED. Also exported over a new HID feature report **`0xfc`** (`src/cmd.cpp`) — 11 bytes: set_khz, cached real_khz, vreg code, ADC ch4 raw — so the web config emulator can show live CPU telemetry (volts/temp math done web-side to keep the firmware HID path float-free).

### Fixed (web telemetry — latent since the slots/diag reports landed)

- **CPU/Clock temperature was a single noisy ADC sample.** The RP2350 temp sensor has a shallow slope (−1.721 mV/°C, ~1 LSB ≈ 0.47 °C) so a lone 12-bit reading swings several tenths of a degree per frame — the displayed value just mirrored the latest noisy sample instead of the true die temperature. New `cpu_temp_raw_smoothed()` in `src/cmd.cpp` averages a 256-sample block then runs a slow EMA (α=0.15, seeded on first call). It is the **single source of truth**: both `render_screen_cpu()` and the `0xfc` web telemetry call it, and the duplicated per-site ADC bring-up was removed (ADC now initialised in exactly one place). `oled.cpp` no longer touches the ADC directly (drops `hardware/adc.h`, adds `cmd.h`).
- **Live web telemetry over WebHID: not feasible on the target setup; abandoned.** A browser-side read-only diagnostic proved Chrome WebHID returns `NotAllowedError` for any report ID **not declared** in the parsed HID report descriptor (declared `0xF7`/`0xF8`/`0xF9` read fine; undeclared `0xFA`/`0xFB`/`0xFC` fail). Declaring them is therefore mandatory for the web read — but doing so (even applied atomically with a matching `wDescriptorLength`, correct bytes identical in shape to the working `0xF6`–`0xF9`, and a `bcdDevice` cache-bust bump) made the device fail to enumerate as a usable HID device on the user's real Windows machine in **two** independent attempts (Device Manager showed it; WebHID and the PlayStation Accessories app did not). The cloned DualSense HID report descriptor cannot be safely extended on this environment. Reverted to the original descriptor (`0x0141`/`0x01B5`, no vendor feature reports, `bcdDevice 0x0100`). Retained with **no USB impact**: the `0xfc` firmware handler and the temperature smoothing/`cpu_temp_raw_smoothed()`. The on-device CPU/Clock OLED screen is fully working and hardware-verified; the web preview's CPU screen stays on representative mock values (the slots/diagnostics web screens were never readable for the same root cause and are likewise mock-only when connected).

### Fixed

- **Low-battery LED keeps blinking after controller disconnect** (`fb68ea5`). When the DualSense's battery dropped low enough to trigger `battery_led_tick`'s blink and the controller subsequently disconnected (typically: battery fully depletes and the BT link drops), the Pico's onboard LED stayed frozen in whichever half-cycle it was in at the moment of disconnect; reconnect-retry windows could even briefly resume blinking. New `battery_led_on_disconnect()` clears blink state, forces LED off, and zeros `last_report_us` so the stale-check early-return blocks any new blink until a fresh 0x31 report arrives on the next connection. Stale-check in the tick also now forces LED off when it fires mid-blink (defense in depth for ungraceful disconnects). Reported by Sura Academy on Discord. Same bug present in upstream — sent back as [awalol/DS5Dongle#101](https://github.com/awalol/DS5Dongle/pull/101).

---

## [0.6.0-oled-edition] — 2026-05-17

Tagged release of the rebase below. UF2s attached to [the GitHub release](https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.6.0-oled-edition) (built by `.github/workflows/release.yml`). No code changes vs the rebase; tag exists so users can install from a stable artifact.

---

## [0.6.0-rebase] — 2026-05-17

Rebased onto upstream `awalol/DS5Dongle` `v0.6.0-hotfix`. All OLED Edition features preserved with no user-visible regression.

### Changed

- **Adopted upstream's `state_mgr` refactor** (`awalol/DS5Dongle#93`) as the new base for controller-state and audio-packet construction. The local speaker / HD-haptic regression fix we shipped in `bff65d6` (re-introducing a 63-byte `state_data` block into every audio packet) is **dropped** — upstream's `state_mgr.cpp` is the proper architectural fix and supersedes the hack. Speaker, HD haptics, and basic rumble all verified working on the rebased firmware. Same fix loteran/DS5Dongle shipped as `c7a8d3c` ~6 h before ours.
- All upstream commits between our prior base (`a2e3a33`) and `v0.6.0-hotfix` are now in our tree: `0a33aae` PR#93 merge, `b1019fb` README update, `54a4b69` config struct comment typo, `f882ff1` adjust default state-init volume, `77bbee5` rumble transfer fix, `c2e0d84` state init after connected, `7bbe37b` state_mgr refactor itself, `9a2c2b4` discoverable / connectable off when connected, `508a841` DISABLE_SPEAKER_PROC option, `b308545` audio.cpp comment, `0ed05d3` rumble hotfix.
- Our `update_discoverable()` helper (gates `gap_discoverable_control` on `slots_any_empty()`) replaces upstream's stricter `gap_*_control(false)` pair on L2CAP connect. Effect: dongle stays discoverable while at least one slot is empty (needed for slot-1/2/3 pairing); only goes dark when all 4 are full. Strictly looser than upstream's rule, but correct for the multi-slot use case.

### Fixed

- **`awalol/DS5Dongle#100` "(v0.6.0) Dongle is detected as a new device on Windows when using different USB ports"** — upstream's `e79c762 remove usb serialnumber #32` zeroed the device descriptor's `iSerialNumber` to work around a SpecialK compat issue, but that broke Windows device identity: users lost per-device volume / app settings every time they moved the dongle to a different USB port. The OLED Edition restores `iSerialNumber = STRID_SERIAL` (per-board unique serial from flash chip ID via `board_usb_get_serial`). Trade-off documented in `src/usb_descriptors.cpp`: re-introduces SpecialK incompatibility (`#32`) for the narrower set of Windows users with that specific tool, in exchange for stable device identity for the broader Windows population.

### Verification

End-to-end on user's hardware after the rebase:
- DS5 pairs cleanly.
- Speaker audio via `scripts/test_speaker.sh --tone 440 3` — audible (load-bearing check that upstream's state_mgr does what we expect).
- Basic rumble works in games (validates we didn't disturb upstream's `0ed05d3` hotfix).
- All 10 OLED screens render correctly with live data.
- Multi-slot pairing: switch between slots, slot_assign on empty, wipe-from-Settings all work.
- PS + Mute hold-2s combo reboot triggers `watchdog_reboot` (validates our `interrupt_loop` addition coexists with upstream's `state_update` flow).

### Unchanged

The full prior CHANGELOG history for `[0.5.4]` and earlier sessions remains accurate and below.

## Post-0.5.4 work before the 0.6.0 rebase — 2026-05-16

### Fixed

- **DualSense speaker + HD haptic actuator regression** — upstream commit `3a31bd7` (2026-05-12, "refactor: add SetStateData and audio send priority") moved the `0x10` SetStateData sub-report out of every `0x36` audio packet and into a one-time L2CAP-open setup. The DS5 hardware requires that sub-report to be re-asserted on every audio frame (the `0x7f 0x7f` Headphones+Speaker volume bytes specifically) or the speaker and HD haptic actuators silently stop producing output. Restored in `src/audio.cpp` with the pre-3a31bd7 packet layout (state_data at `pkt[11..75]`, haptic at `pkt[76..141]`, speaker at `pkt[142..343]`). Same fix shipped independently by loteran/DS5Dongle as commit `c7a8d3c` ~6 h before ours; credit to loteran for the clearer hardware-side explanation in their commit message.
- **USB UAC1 SET_CUR Volume request no longer overrides flash-persisted speaker_volume.** PipeWire / PulseAudio re-apply their last-known UAC1 volume on every device reconnect, which had silently overridden whatever the user had saved in the OLED Settings menu. The in-memory `volume[]` array still tracks live host volume; only the flash sync was removed. Fix borrowed from loteran/DS5Dongle commit `03fa1e4`.

### Added

- **Audio Auto Haptics** — derive haptic feedback from the speaker audio (UAC channels 0/1) for games that send sound but no per-frame haptic data, e.g. Ghost of Tsushima on Linux + Steam. DSP is a 1-pole low-pass + envelope follower + modulation + soft-clip (`x / (1 + |x|)`, avoids `tanhf` on Cortex-M33), borrowed from loteran/DS5Dongle commit `5d6bc2f`. Four modes selectable from the OLED Settings menu: **Off** / **Fallback** / **Mix** / **Replace**. Default is **Fallback** — derived rumble fires only after the game has been silent on the native haptic path (channels 2/3) for ~1 s, so games that send native HD haptics (Spider-Man Remastered) are not overridden, while games that don't (Ghost of Tsushima) get derived haptics out of the box. Gain (0–200 %) and LP cutoff (80 / 160 / 250 / 400 Hz) are also tunable from the Settings menu.
- **Audio Diagnostics counters** on the OLED Diagnostics screen: `USB aud N/s` (UAC1 frames per second arriving from the host) and `BT 0x32 N/s` (audio packets emitted to the DS5 per second). Lets the user verify the speaker/haptic path is actually moving bytes without needing a UART cable. Used to triage the speaker regression above.

---

## [0.5.4] — 2026-05-16

First full OLED Edition release. Includes upstream's v0.5.4 base plus the audit pass and the entire OLED add-on feature set.

### Added — OLED display add-on

Requires a Waveshare [Pico-OLED-1.3](https://www.waveshare.com/wiki/Pico-OLED-1.3) (128×64 SH1107). Firmware drives it automatically when present and no-ops gracefully when absent.

- **Boot splash** (1.5 s) showing firmware version on power-on.
- **10 screens**, cycled with KEY0 (forward) / KEY1 (back, except where contextual):
  1. **Status** — connection state, paired BD address, battery % with pixel-icon battery, live stick / D-pad / face-button / L1-R1 / L2-R2 trigger visualization.
  2. **Slots** — persistent 4-slot multi-controller pairing (see below).
  3. **Lightbar Color Picker** — tilt-to-RGB live preview on the controller's lightbar, with 4 user-savable favorite slots (△ ○ ✕ □) and three effect presets (Breathing, Rainbow, Fade).
  4. **Trigger Test** — cycles 7 DS5 adaptive trigger effects (Off / Feedback / Weapon / Vibration / Bow / Galloping / Machine Gun) on both L2 and R2, bitpacked per [dualsensectl](https://github.com/nowrep/dualsensectl)'s reverse-engineering.
  5. **Gyro Tilt** — live X/Y/Z accelerometer values + 40×40 crosshair box that tracks tilt in real time.
  6. **Touchpad** — live render of finger positions on the touchpad surface, with a finger count.
  7. **Diagnostics** — uptime, BT state, HCI / audio-FIFO / opus-FIFO counter stubs (kept for future wiring).
  8. **RSSI** — live BT signal strength of the active link, dBm + bar.
  9. **VU Meters** — live peak meters for the speaker + haptic audio paths.
  10. **Settings** — persistent on-device editor for the 8 firmware config fields, plus "Reset to defaults" (hold △ 2 s) and "Wipe all slots" (hold △ 2 s).
- **OLED brightness control** — KEY1 long-press cycles brightness levels.
- **Auto-dim** after 5 minutes of input idle (lifespan / burn-in protection).
- **Soft-reboot recovery** without unplugging USB:
  - OLED KEY0 **double-click** (~400 ms window) → `watchdog_reboot`.
  - DS5 `PS + Mute` held for 2 seconds → `watchdog_reboot` (works without the OLED).
- **Pixel-art icons** in the Status screen header (link indicator + battery icon).

### Added — 4-slot persistent multi-controller pairing

- Bond up to 4 DualSenses; switch between them from the **Slots** OLED screen.
- Active slot persisted in the existing flash-backed config; dongle reconnects to the last-used controller on boot.
- D-pad ▲▼ to move cursor, △ to switch to the cursor slot (disconnect current ACL, restart inquiry filtered to the new slot's bd_addr), □ hold 1.5 s to wipe a single slot.
- "Wipe all slots" item in the Settings menu drops all 4 stored bd_addrs + all BTstack link keys in one shot.
- Inquiry filter on `HCI_EVENT_INQUIRY_RESULT` enforces slot ownership: devices stored in other slots are skipped; empty slots auto-assign on the first L2CAP HID_CONTROL channel open.
- Dongle stops being BT-discoverable once all 4 slots are full (security tightening; was permanently discoverable in upstream).
- Storage: BTstack's TLV link-key DB holds the keys (`NVM_NUM_LINK_KEYS=4`, unchanged from upstream); a new dedicated flash sector holds the 4 bd_addrs + occupancy bits + magic word.
- Multi-slot UX modeled on [zurce/DS5Dongle-OLED](https://github.com/zurce/DS5Dongle-OLED). Credit to zurce.

### Added — security / correctness audit pass

Critical and high-severity fixes on the core bridge code. Many of these have since landed upstream independently; this changelog captures what this fork shipped.

- **C1**: 4.8× stack-overflow in `core1_entry`'s `out_buf` (200 floats vs. 960 floats the resampler/encoder actually writes/reads). Root cause of the long-standing "audio may experience slight stuttering" known issue. Buffer resized and Opus return value now checked.
- **C2 + H5**: Variable-length stack array in `set_feature_data` sized by host-controlled length (potential stack blowup). Replaced with a bounded fixed buffer + length validation; CRC bounds tightened so `len < 4` no longer wraps to a huge `size_t`.
- **C3**: Unbounded `memcpy` into a 78-byte stack buffer in `tud_hid_set_report_cb` for HID report 0x02 (overflow if `bufsize > 76`). Bounded.
- **H1**: `tud_hid_get_report_cb` wrote `feature_data.size() - 1` bytes into the host-supplied buffer without clamping to `reqlen` (host-buffer overflow). Clamped.
- **H2**: OOB read in `on_bt_data` (`data[56]` / `memcpy(.., data+3, 63)` with no length check on the incoming BT frame). Bounded.
- **H3**: Same pattern in `l2cap_packet_handler` (`packet[3]` read with no size check). Bounded.
- **H4**: UAC1 volume parsed as `uint16` instead of signed `int16` — non-conformant hosts could crank haptic gain to 256× and saturate everything. Fixed sign extension.
- **H7**: BT report sequence counter in `main.cpp` cycled with period 16 (incremented as `int`, written as `(c<<4)`). Replaced with the correct `(c+1) & 0x0F` wrap used in `audio.cpp`.
- **N1**: Pairing-failure recovery: three `gap_inquiry_start(30)` calls were commented out in `bt.cpp`'s error paths (HCI command status, connection complete, authentication complete). Dongle would soft-brick after any pairing failure that didn't end in a disconnect. Uncommented.
- **N2**: Removed printf of the bonding link-key to UART on every reconnect.
- **N3**: CRC-helper bounds: `fill_output_report_checksum` / `fill_feature_report_checksum` underflowed `size_t` and wrote at negative offsets on `len < 4`. Guarded.
- **N4**: HCI command-send return values logged so a future stuck-dongle report has observability.
- **N5**: Watchdog enabled (8 s). Hangs now recover automatically instead of needing a power-cycle.

### Added — pairing posture hardening

- Tightened `gap_discoverable_control(1)` — the dongle now only advertises as pairable when at least one slot is empty. Once all 4 slots are full, it goes non-discoverable (still connectable to bonded controllers).
- (Carried over from upstream's own hardening; documented here for completeness.)

### Changed

- Project rebranded as **OLED Edition** to differentiate from upstream. UF2 artifact renamed: `ds5-bridge.uf2` → `ds5-bridge-oled.uf2`.
- README rewritten with full hardware section (Pico 2 W + Pico-OLED-1.3 SKUs, vendor links, prices), all 10 OLED screen mockups in the new cycle order, and explicit `TINYUSB 0.20.0` pin requirement (the 0.18.0 bundled with Pico SDK 2.2.0 lacks the 4-arg form of `TUD_AUDIO_EP_SIZE` used by this project's `tusb_config.h`).
- KEY1 short-press: was a 250 ms test-rumble burst on most screens; now cycles **backward** through screens (mirror of KEY0). Still cycles trigger preset on Trigger Test and lightbar mode on Lightbar (their primary in-screen interactions).
- Screen cycle order reorganized: **Status → Slots → Lightbar → Trigger Test → Gyro Tilt → Touchpad → Diagnostics → RSSI → VU Meters → Settings**. Settings last; the three "test" stimulus screens grouped together; diagnostic screens grouped together. Screen indices are symbolic constants (`kScreenStatus`, `kScreenSlots`, …) so future reorders are a one-block edit.

### Fixed

- `config_default()` was declared in `config.h` but never defined upstream (latent "undefined symbol" → linker "dangerous relocation" if anything called it). Implemented (fills body with `0xFF`, runs `config_valid()` — same path as a freshly-erased flash sector).
- GitHub Actions workflow `cp` paths corrected to match the `ds5-bridge-oled.uf2` produced after the CMake `OUTPUT_NAME` rename. (Workflows had failed on every push since the rebrand commit.)

### Build

- TinyUSB pinned to `0.20.0` (required; see Build Instructions in README).
- Pico SDK 2.2.0 + toolchain `14_2_Rel1` validated. Pico 2 W (RP2350) is the primary target.
- `CMakeLists.txt` adds `src/oled.cpp` + `src/slots.cpp` to the executable target, links `hardware_spi`.
- `OUTPUT_NAME` set to `ds5-bridge-oled` so the UF2 reflects the project name.

### Acknowledgements

- **[awalol/DS5Dongle](https://github.com/awalol/DS5Dongle)** — upstream base. This fork is a strict superset that tracks upstream and layers add-on features.
- **[zurce/DS5Dongle-OLED](https://github.com/zurce/DS5Dongle-OLED)** — pixel-art icon approach, the "hold for factory reset" UX pattern, and the multi-slot persistent pairing model.

---

[0.5.4]: https://github.com/MarcelineVPQ/DS5Dongle-OLED-Edition/releases/tag/v0.5.4
