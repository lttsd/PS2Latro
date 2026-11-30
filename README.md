# PS2Latro (unofficial fan port of balatro)

A fan-made recreation of Balatro for the PlayStation 2, written in C with gsKit.
It is not affiliated with LocalThunk or Playstack. It does not include any game assets:
you need your own copy of Balatro to build `Balatro.pak`.

## Play it
1. Download `balatro.elf` from the latest release.
2. Build `Balatro.pak` from your own Balatro.exe (see below).
3. Put `balatro.elf`, `Balatro.pak` and `settings.ini` in the same folder on a USB drive and launch the ELF
   with uLaunchELF or a similar loader.

On startup the game asks where to save: USB, a memory card, or nowhere.

## Build Balatro.pak
You need a legal copy of Balatro (Steam).

**Windows:** double-click `build_pak.bat`. It looks for `Balatro.exe` next to `make_pak.py`,
then in your Steam library. If Python 3, ffmpeg or Pillow are missing it installs them (Windows 10/11, through winget), then writes `Balatro.pak` next to the .bat.

**Other systems:** needs Python 3, Pillow and ffmpeg in your PATH.
```
pip install pillow
python3 tools/make_pak.py /path/to/Balatro.exe Balatro.pak
```

Item names in Spanish are read from your Balatro.exe. Part of the Spanish text is not included in this
repository, so the Spanish option may show some English descriptions.

## Build balatro.elf
Install ps2dev (PS2SDK and gsKit), set `PS2DEV`, `PS2SDK` and `GSKIT`, then run `touch src/main.c` and `make`.

## Credits
Based on PSPalatro by internalregister and Luxotick. See NOTICE.
