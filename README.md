# Zombie Killer

**Arcade light-gun shooter for an LCD + PC.** CRT scan-line guns are dead. This stack puts the same point-then-shoot feel on a modern monitor: IR laser + webcam tracker, Arduino Leonardo HID, Unity on-rail game.

[![Python](https://img.shields.io/badge/Python-3.9-3776AB?logo=python&logoColor=white)](https://www.python.org/)
[![OpenCV](https://img.shields.io/badge/OpenCV-4-5C3EE8?logo=opencv&logoColor=white)](https://opencv.org/)
[![Arduino](https://img.shields.io/badge/Arduino-Leonardo-00878F?logo=arduino&logoColor=white)](https://www.arduino.cc/)
[![Unity](https://img.shields.io/badge/Unity-C%23-000000?logo=unity&logoColor=white)](https://unity.com/)
[![Release](https://img.shields.io/github/v/release/eddiewsh/Zombie-Killer?label=Windows%20build)](https://github.com/eddiewsh/Zombie-Killer/releases/latest)

<p align="center">
  <img src="docs/screenshots/gameplay-gun.jpg" width="92%" alt="Playing Zombie Killer with the light gun pointed at the laptop" />
</p>
<p align="center"><em>Light gun on the monitor — point, shoot, survive.</em></p>

<p align="center">
  <img src="docs/screenshots/boss-fight.jpg" width="92%" alt="Boss fight and stage clear" />
</p>
<p align="center"><em>Boss fight. Clear the pack, then congratulations.</em></p>

<p align="center">
  <img src="docs/screenshots/lightgun-assembled.jpg" width="48%" alt="Assembled light gun with Arduino Leonardo and IR laser" />
  <img src="docs/screenshots/gameplay.jpg" width="48%" alt="First-person on-rail gameplay" />
</p>

## Play

Windows build is on [Releases](https://github.com/eddiewsh/Zombie-Killer/releases/latest) (`ZombieKiller-windows.zip`, ~195 MB). GitHub git rejects files over 100 MB, so the player is not in the tree.

Unzip → `Game/fyp.exe`. Mouse works without the light gun. The gun + tracker still map to mouse/keyboard if you want the arcade loop.

---

## What is actually special

A CRT light gun times the electron beam. An LCD has no beam. The replacement is three independent pieces that meet at the OS input layer:

1. **IR aiming** — laser on the monitor, IR-filtered webcam, 4-corner homography, brightest-spot → `pyautogui` cursor.
2. **HID gun** — Arduino Leonardo enumerates as keyboard + mouse. Trigger is `Mouse.click()`. Analog button pack maps to reload / abilities.
3. **On-rail FPS** — Unity title *Zombie Killer*. Camera rides a node spline; the player only aims and shoots.

This repo is the **full arcade loop**, not a lone OpenCV snippet. A smaller tracker demo lives in [`Laser-Tracker-With-Webcam`](https://github.com/eddiewsh/Laser-Tracker-With-Webcam).

---

## Product walkthrough

### 1. Light gun

<p align="center">
  <img src="docs/screenshots/toy-gun-case.jpg" width="32%" alt="Toy 1911 case before electronics" />
  <img src="docs/screenshots/lightgun-side.jpg" width="32%" alt="Side of assembled gun with IR pointer" />
  <img src="docs/screenshots/lightgun-grip.jpg" width="32%" alt="Holding the light gun" />
</p>

Toy 1911 shell. Arduino Leonardo on the slide. Analog 5-button module above the trigger. Microswitch behind the trigger. IR laser pointer under the barrel (bought separately — discrete IR emitters were too expensive / hard to source). USB to the PC.

UNO was the original plan. Leonardo won because it can be a USB HID device; UNO cannot without extra silicon.

<p align="center">
  <img src="docs/screenshots/button-module.jpg" width="48%" alt="Five-colour analog button module" />
</p>

Colour pack is one analog pin (`A5`); each colour is a voltage window. Trigger is digital pin `7` (`INPUT_PULLUP`).

| Button | Colour | Analog window | HID | In-game |
|--------|--------|---------------|-----|---------|
| SW1 | Yellow | `< 10` | `a` | Infinite ammo |
| SW2 | Blue | `130–160` | `w` | Slow motion |
| SW3 | Green | `330–360` | `s` | One-shot kill |
| SW4 | Red | `500–530` | `d` | Shield |
| SW5 | White | `600–630` | `r` | Reload |
| Trigger | — | pin 7 LOW | left click | Fire / confirm |

Firmware: [`firmware/lightgun.ino`](firmware/lightgun.ino)

### 2. IR receiver

<p align="center">
  <img src="docs/screenshots/webcam.jpg" width="32%" alt="USB webcam used as IR sensor" />
  <img src="docs/screenshots/calibration.jpg" width="32%" alt="Four-corner monitor calibration" />
  <img src="docs/screenshots/track-laser.jpg" width="32%" alt="Track Laser window with IR spot" />
</p>

Webcam films the monitor. Visible-light filter on the lens so the IR hit is the only bright blob. Double-click TL → TR → BL → BR, `getPerspectiveTransform` warps that quad to the desktop, then `minMaxLoc` on the grayscale frame drives the cursor.

```
webcam → 4-corner pick → warpPerspective → brightest pixel → pyautogui.moveTo
```

A CSR-DCF tracker was tried for lag. Same lag. The webcam frame rate is the bottleneck; software cannot invent photons. Filter **does** kill ambient noise (tested).

Tracker: [`vision/laser_tracker.py`](vision/laser_tracker.py)

### 3. Zombie Killer (Unity)

<p align="center">
  <img src="docs/screenshots/menu.jpg" width="48%" alt="Main menu" />
  <img src="docs/screenshots/hud-abilities.jpg" width="48%" alt="HUD with revolver cylinder and abilities" />
</p>

First-person on-rail shooter. 5 HP, 6-round revolver, two industrial stages. Clear condition: every enemy down. Fail: HP = 0.

<p align="center">
  <img src="docs/screenshots/stage-1.jpg" width="48%" alt="Stage 1 compound in Unity" />
  <img src="docs/screenshots/stage-2.jpg" width="48%" alt="Stage 2 industrial lot" />
</p>

<p align="center">
  <img src="docs/screenshots/rail-system.jpg" width="48%" alt="Rail nodes and fight-zone gizmos" />
  <img src="docs/screenshots/enemy.jpg" width="48%" alt="Enemy mesh in the yard" />
</p>

Rail is a spline of Transform nodes. A fight zone holds the camera until that pack is dead. HUD: timer, hearts, cylinder ammo, ability overlays (red filter = slow-mo, blue filter = shield).

---

## Architecture

```mermaid
flowchart LR
  subgraph Gun["Light gun"]
    Laser["IR laser pen"]
    Trig["Trigger switch"]
    Pack["Analog 5-button pack"]
    Leo["Arduino Leonardo"]
  end

  subgraph PC["PC"]
    Cam["Webcam + IR filter"]
    CV["OpenCV tracker"]
    OS["OS mouse / keyboard"]
    U["Unity — Zombie Killer"]
  end

  Laser -->|"IR hit on LCD"| Cam
  Cam --> CV
  CV -->|"cursor"| OS
  Trig --> Leo
  Pack --> Leo
  Leo -->|"HID click + keys"| OS
  OS --> U
```

No custom gamepad protocol. The game sees a mouse and a keyboard. That is the point: any PC shooter can take this gun.

---

## Repository layout

```
├── firmware/lightgun.ino      # Leonardo HID: trigger + analog pack
├── vision/laser_tracker.py    # 4-corner warp + IR blob → cursor
├── vision/requirements.txt
└── docs/screenshots/          # hardware photos + in-engine stills
```

Unity C# lived in the editor project and is not in this dump (only the compiled `Assembly-CSharp.dll` inside the player). The Windows player is a [Release](https://github.com/eddiewsh/Zombie-Killer/releases/latest), not a git blob — two asset files are over GitHub’s 100 MB git limit.

---

## Run the tracker

Windows (original capture path used `CAP_DSHOW`). Webcam + laser + a monitor.

```bash
cd vision
python3 -m pip install -r requirements.txt
python3 laser_tracker.py
```

1. Double-click the four corners of the monitor in the `image` window: **top-left, top-right, bottom-left, bottom-right**.
2. Fit the IR filter. Point the laser at the screen.
3. Cursor follows the warped brightest spot. `Esc` exits.

## Flash the gun

Arduino IDE → Leonardo → [`firmware/lightgun.ino`](firmware/lightgun.ino). USB to the PC. Pull trigger = left click. Colour buttons = keys in the table above.

---

## Tests

| Piece | What was checked | Result |
|-------|------------------|--------|
| Tracker | Warp + track at the same time | Works; ambient light false-locks without the filter |
| Filter | Noise with the IR lens on | Accuracy up; cursor still lags on a cheap webcam |
| CSR-DCF | Software lag fix | No change — camera FPS is the limit |
| Gun | Analog pack prints letters | Each colour maps to the HID key |
| Game | Shoot damages enemy, ammo decrements | Pass; reload felt slow |
| Game | Walk / attack / death clips | Pass; attack clip and player-hit feedback were not in sync |

Assets from the [Unity Asset Store](https://assetstore.unity.com/). CSR-DCF: Lukezic et al., CVPR 2017.
