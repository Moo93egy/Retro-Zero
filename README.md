# Retro-Zero TV

An unofficial fork of [Retro-Zero](https://github.com/geo-tp/Retro-Zero) by **geo-tp** that adds an HDMI monitor and game
controllers. Package `retro-zero-tv`. It is not supported by geo-tp; their own README follows below.

![The menu on the monitor](docs/monitor-menu.png)

### What is new

- **Monitor:** plug in HDMI and the menus and games appear there, sharp and in their original shape. The Zero's own screen
  goes on, with half as many pictures in games. Upright arcade games stand upright on the monitor. Plug and unplug it at
  any time.
- **Sound** follows the picture to the monitor and comes back when it is unplugged.
- **Controllers** by USB or Bluetooth, for two players and in the menus.
- It works for every user of the Zero; the public source of the original expects the user `pi`.

### Beside the original

Both can be installed. They share the games in `~/roms` and the emulators, saves and system files in `~/retrozero`.
Settings are separate (`~/.retro-zero-tv.cfg`); on the first start they are copied from the original. Don't run both at
once.

### Settings for the monitor

| Setting | Choices |
|---|---|
| TV: Picture | Original shape, Fill the screen, Off |
| TV: Sound | On the TV, On the Zero (for a monitor without speakers) |
| TV: Pixels | Sharp, Soft (enlarged pixels are blended) |
| PS1: Graphics | Double resolution, "Double resolution, faster" (less work, but faults in some games), As on the console |

While a "TV" setting is selected, the line above shows the size, the way to the monitor and the speed of the last game, for
example `1280x720, desktop, 60 of 60 pictures/s`.

The systems that use the 3D chip (N64, Dreamcast, PSP) share its 64 MB of graphics memory with the monitor. The monitor's
picture is then calculated in 960x540.

### Controllers

| Button | In a game | In the menus |
|---|---|---|
| Cross or stick | directions, analogue where the game knows it | move; right jumps ahead in the list of games |
| A, or cross on PlayStation; the right button on Nintendo pads | as on the console, by position | choose |
| B, or circle; the lower button on Nintendo pads | as on the console, by position | back |
| Start | Start | choose |
| Select and Start together for a second | back to the menu | |

The first controller and the keyboard are player 1, the second controller is player 2. Buttons can be given another use in
Settings, "Input: Remap buttons". The keyboard works as in the original.

### Build the package

On Ubuntu 24.04, `scripts/build-deb.sh` writes `dist/retro-zero-tv_<version>_arm64.deb`. `tests/run.sh` tests where pictures go
and how controllers are read. `RETROZERO_FPS=1` prints the speed of the monitor. Credit and licences: [packaging/copyright](packaging/copyright).

---

# Retro-Zero

![Retro Zero running on Cardputer Zero](retro_zero_01.jpg)

Retro-Zero is a  Libretro-based emulator frontend designed for the **Cardputer Zero**.


## Supported systems

| Name | Core | Supported extensions |
|---|---|---|
| Nintendo Entertainment System | QuickNES | `.nes`, `.fds`, `.unf`, `.unif` |
| Super Nintendo | Snes9x | `.sfc`, `.smc`, `.fig`, `.swc`, `.bs`, `.st` |
| Game Boy | Gearboy | `.gb` |
| Game Boy Color | Gearboy | `.gbc`, `.gb` |
| Game Boy Advance | mGBA | `.gba`, `.gbc`, `.gb`, `.zip` |
| Nintendo 64 | Mupen64Plus GLES2 | `.n64`, `.v64`, `.z64`, `.bin` |
| Mega Drive / Genesis | Genesis Plus GX | `.md`, `.gen`, `.bin`, `.smd` |
| Master System | Genesis Plus GX | `.sms` |
| Game Gear | Genesis Plus GX | `.gg` |
| Dreamcast | Flycast | `.cdi`, `.gdi`, `.chd` |
| Naomi / Atomiswave | Flycast | `.zip` |
| Neo Geo | FBNeo | `.zip` |
| Neo Geo Pocket | Mednafen NGP | `.ngp`, `.ngc` |
| FBNeo Arcade | FBNeo | `.zip` |
| MAME 2010 | MAME 2010 | `.zip` |
| PlayStation | PCSX ReARMed | `.cue`, `.bin`, `.chd`, `.pbp`, `.iso`, `.m3u` |
| PSP | PPSSPP | `.iso`, `.cso`, `.pbp`, `.elf`, `.prx`, `.chd` |
| PC Engine | Mednafen PCE Fast | `.pce`, `.sgx` |
| MSX / MSX2 | blueMSX | `.rom`, `.mx1`, `.mx2` |
| Atari 2600 | Stella 2014 | `.a26`, `.bin` |
| Atari 7800 | ProSystem | `.a78`, `.bin` |
| Atari Lynx | Handy | `.lnx` |
| WonderSwan | Mednafen WonderSwan | `.ws`, `.wsc` |


## Emulator cores

The emulator cores used by this project are prebuilt Libretro `.so` cores for the **Cardputer Zero / ARM64 Linux** environment.

Cores are **not all required to be present upfront**. Each core is downloaded on demand the first time it is needed, if the corresponding `.so` file is not already available locally.

If needed, cores can also be added manually by placing the `.so` files in:

```txt
/home/pi/retrozero/cores
```

For example:

```txt
/home/pi/retrozero/cores/quicknes_libretro.so
/home/pi/retrozero/cores/snes9x_libretro.so
/home/pi/retrozero/cores/mupen64plus_libretro.so
/home/pi/retrozero/cores/ppsspp_libretro.so
```

## ROM directories

By default, ROMs are expected under:

| System | Directory |
|---|---|
| NES | `/home/pi/roms/nes` |
| SNES | `/home/pi/roms/snes` |
| GB | `/home/pi/roms/gb` |
| GBC | `/home/pi/roms/gbc` |
| GBA | `/home/pi/roms/gba` |
| N64 | `/home/pi/roms/n64` |
| Mega Drive | `/home/pi/roms/md` |
| Master System | `/home/pi/roms/sms` |
| Game Gear | `/home/pi/roms/gg` |
| Dreamcast | `/home/pi/roms/dc` |
| Naomi / Atomiswave | `/home/pi/roms/naomi` |
| Neo Geo | `/home/pi/roms/neogeo` |
| FBNeo | `/home/pi/roms/fbn` |
| MAME | `/home/pi/roms/mame` |
| PS1 | `/home/pi/roms/ps1` |
| PSP | `/home/pi/roms/psp` |
| PC Engine | `/home/pi/roms/pce` |
| MSX | `/home/pi/roms/msx` |
| Atari 2600 | `/home/pi/roms/a2600` |
| Atari 7800 | `/home/pi/roms/a7800` |
| Atari Lynx | `/home/pi/roms/lynx` |
| WonderSwan | `/home/pi/roms/ws` |

You can use the **ROM Upload** features to directly import ROM to your device.

## Controls
You can rebind the keys to external USB or Bluetooth controllers, making the controls more flexible.

[Cardputer-Accessories repo](https://github.com/AndreiVladescu/Cardputer-Accessories) to get the 3D model for D-Pad that you can put on the Cardputer's keys. 

[![A render of the 3D DPAD model](https://github.com/geo-tp/Cardputer-Game-Station-Emulators/raw/xip_load/images/cardputer_gamepad_render.jpg
)](https://github.com/AndreiVladescu/Cardputer-Accessories)


## Saves

Save files are stored under:

```txt
/home/pi/retrozero/saves/
```

Each system has its own save subdirectory.

Example:

```txt
/home/pi/retrozero/saves/n64
/home/pi/retrozero/saves/ps1
/home/pi/retrozero/saves/psp
/home/pi/retrozero/saves/gba
```

---
