# DQV Recompiled — Expanded Wagon

Take **12 regular party members** on the road in Dragon Quest V. Pick up to four fighters and keep the other eight in the wagon, or travel with one fighter and eleven reserves. Two noncombat guest records remain separate.

This copy-in source addon targets [GoldieLeGenie/DQV-Recompiled 1.0](https://github.com/GoldieLeGenie/DQV-Recompiled/tree/1.0) at commit `ee9d9b4a9e2863a59aa6daf86cb5be1151f21c2c`. The archive contains source, tests and documentation. Use your own European DS game data.

**[Download DQV-Recompiled-Expanded-Wagon for 1.0](https://github.com/OMGitsMatt45/DQV-Recompiled-Expanded-Wagon/releases/download/1.0/DQV-Recompiled-Expanded-Wagon-for-1.0.zip)** · Source addon for Windows. Use your own European DS ROM. Back up your saves before installing.

## Playing

Once the wagon is available, the higher capacity applies automatically. Use **Misc → Line-up** to choose your frontline. In battle, use **Party** to swap a single fighter or select a new formation. On a full team, **Attributes** has three pages. The item and sorting menus still offer the Bag or Whole Party option.

Story restrictions on wagon access, the four-fighter limit, monster recruitment odds and the total monster collection limit remain in effect. The original marriage choices stay in place. To marry two or three women, install [Polyamory](https://github.com/OMGitsMatt45/DQV-Recompiled-Polyamory) instead. It already includes Expanded Wagon.

## Install on Windows

1. Extract a fresh [DQV Recompiled 1.0 source tree](https://github.com/GoldieLeGenie/DQV-Recompiled/archive/refs/tags/1.0.zip) and back up your saves. Use the folder containing `build.bat`, `game` and `native`.
2. If using the [DQV Recompiled Debug Addon for 1.0](https://github.com/OMGitsMatt45/DQV-Recompiled-Debug-Addon), install that addon first, including its CMake file. Skip this step for Expanded Wagon alone.
3. From this addon copy the `game`, `native`, `tests` and `docs` folders into the source tree. Merge directories and replace matching files. **Expanded Wagon goes last** so its copy of `game/src/main/status/PartyStatusUtility.cpp` can support both modules.
4. Put your European `YV5P` DS ROM in `ROMandOBBfileHere`. HD audio is optional and uses your own Android OBB files. The upstream build needs Visual Studio 2022 or 2026 with Desktop development with C++, Windows SDK, CMake and internet for the first dependency download.
5. Run the original `build.bat` and launch `dist\DragonQuestV.exe`. Allow a full rebuild. Keep your existing installation separate.

## Saves and rollback

The addon writes to **`saves\expanded-wagon\` beside the executable**. To continue a previous game, put a copy of your original `saves` folder beside the new executable before first launch. Include the `.identity` file when present.

On startup, if the expanded save is absent, the addon copies the local `dqv_eur.sav`, its identity, settings and achievements into the new folder when available. It leaves the original files in place. Once an expanded save exists it takes precedence. Further progress in the two builds is independent.

Keep backups of both folders. To return to unmodified DQV, launch the original game with its original save. **Do not load the expanded save in a stock build**. Both images are 65,536 bytes and the original reader cannot interpret the extra references. Copy the entire expanded folder when moving between wagon builds.

## Verification

See [tests and limitations](docs/wagon-testing.md) for the 12-member test roster, save format, replay commands and remaining playtest coverage. This is a tested development build. A full story playthrough remains outstanding.
