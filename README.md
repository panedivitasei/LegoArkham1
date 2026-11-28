# LegoArkham1
Arkham-style gameplay mod for the steam release of LEGO Batman 1.

![Gliding over the street](docs/glide1.png)
![Zipping up a grapple line](docs/grapple.png)

## Compatibility
This mod is only compatible with the below Steam version of Lego Batman: The Videogame
| Executable | File version | Steam build |
|---|---|---|
| LEGOBatman.exe | 1.0.0.0 | 19129138 |

## Features
- Third-person camera
- Mouse look and Arkham-style keyboard controls
- Mouse for batarang reticle
- Quick grapple: Press F to fire from any spot near a grapple point
- Glide: Hold jump to glide with Batman, Batgirl or Robin while wearing their default suit
- Glide Suit repurposed to enable flight
- Updated vehicle handling for the Batmobile, Batboat and Batwing to work with the mod's camera
- Save Game option in the pause menu to auto save
- Toggle Player 2 with F2
- Updated Control Config menu and defaults
- And much more

## Fixes
- Borderless Window Mode
- Alt+F4 to close the game

## Install
Download the release and extract it to your root folder. `dinput8.dll` goes beside the LEGOBATMAN.exe and the mod files go in `scripts`.
`dinput8.dll` is [Ultimate ASI Loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader), which loads `scripts\LegoArkham1.asi` and other `.asi` mods in that folder.
Updating from 0.4.0 or older: You can delete the old `LegoArkham.ini` and `LegoArkham_glide_*.an3` files, since the mod now reads them from `scripts`.
Should work with either an extracted or unextracted game. 
Settings can be configured in `scripts\LegoArkham.ini`.

## Building
Needs Visual Studio 2022 and CMake.

```sh
cmake -B build -A Win32
cmake --build build --config Release
```

## Credits
Thanks to [Bario](https://www.youtube.com/@BarioTheWeird) for the Batman, Batgirl, and Robin glide/cape animations. 
