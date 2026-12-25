# Expanded Wagon verification

This addon was built and tested on Windows with DQV Recompiled 1.0, European game data, English text and the Win32 release configuration. Tests used isolated saves. The 12-person group below was created by the test harness. The stock marriage story still allows one bride.

## Roster used for testing

| Position | Party member | Player ID |
| --- | --- | --- |
| 1 | Hero | 1 |
| 2 | Bianca | 4 |
| 3 | Nera | 9 |
| 4 | Debora | 10 |
| 5 | Son | 13 |
| 6 | Daughter | 14 |
| 7 | Saber, adult | 19 |
| 8 | Sancho | 11 |
| 9 | Tuppence | 12 |
| 10 | Dwight | 214 |
| 11 | Starkers | 142 |
| 12 | Rebjørn | 145 |

The IDs are player records in this build. The four special monster records are separate from the ordinary recruitment count. Saber is counted once. Dwight is a third-generation recruit. [Starkers](https://dragon-quest.org/wiki/Starkers) and then [Rebjørn](https://dragon-quest.org/wiki/Rebj%C3%B8rn) are postgame recruits. See the [DS monster recruitment guide](https://gamefaqs.gamespot.com/ds/942423-dragon-quest-v-hand-of-the-heavenly-bride/faqs/59379).

The two additional noncombat guests use IDs 8 and 15. They have separate rear positions. The daughter is a regular member. Combat-capable story companions still use the normal battle rules.

## Repeat the automated checks

### Save records

From a Visual Studio Developer PowerShell in the addon folder, use Python 3 and a C++20 compiler. This test works before installation and needs no game files.

```powershell
python tests/wagon/run_host_tests.py
```

The test compiled and passed 4,032 randomized round trips. It also checked a legacy record with the daughter and a guest, invalid player IDs, duplicate links, invalid reserve or active positions and an unknown extension version.

### Gameplay

After following the [installation instructions](../README.md), run the following from the merged source root. Supply a packed executable. The script copies it into a fresh temporary directory, uses a hidden game window, runs frame-based inputs and checks the game journal and save data. Use the default English menus and run Python with assertions enabled.

```powershell
python tests/wagon/replay.py dist/DragonQuestV.exe
```

For a build with the matching Debug Addon installed first, use the following command to also check the XP multiplier.

```powershell
python tests/wagon/replay.py dist/DragonQuestV.exe --exp 4
```

Both packed builds passed these checks.

- Start in Gotha with four active characters and eight reserves. Defeat a weakened enemy and return to the field. All 12 receive 2 XP each, or 8 XP each at 4×.
- Select Rebjørn, Starkers, Dwight and Tuppence from positions 12 through 9 in the battle formation menu. Check that all original records remain with the same HP and XP.
- Keep one fighter out and eleven inside. Reject a thirteenth regular member, then accept both noncombat guests. Split to the Hero for one frame and restore the group in order.
- Use Quick Save through the game menu. Check the save size and extension marker. Restart the process and resume through the title screen. Compare the positions, IDs, HP and XP of all 14 members.

For diagnostics, `DQV_WAGON` chooses the number of active fighters from 1 to 4 when creating a test party. `DQV_ROSTER` lists snapshot frames. Each journal snapshot lists the active, reserve and guest counts followed by player ID, HP and XP for each member. `DQV_SPLIT_TEST` splits and rejoins a test party over two frames. These diagnostics are off by default.

## Additional development checks

These checks used separate test runs. They are outside the automated replay above.

- A monster joined through the post-battle prompt with 11 regulars present and filled slot 12. In a packed run with a full team and both guests, a replacement removed Saber, preserved the order of the other 11 and added player record 40 in the last position. Both guests retained their HP and XP.
- Checked the third reserve page in battle with one fighter and eleven reserves. Swapped the final member into the active position. Checked three Attributes pages, Line-up, magic, equipment, tactics, sorting, Whole Party and a Bag transfer to Rebjørn.
- Loaded an unextended two-member quick save through the title screen and checked that the original files were preserved. A separate instrumented test build wrote two different church saves through the synchronous and asynchronous save routines. Both loaded in the correct slots through the title screen. The temporary save shortcuts are excluded from this addon.
- Checked the script conditions for a full party and one free space, plus scripted removals from 12 to 11 and 12 to 1. These isolated checks do not cover whole story sequences.

The forced battle journal can report a division by zero handled by the DS compatibility code. Earlier runs without Expanded Wagon recorded the same diagnostic. The tested battles completed and returned to the field.

## Save format and rollback

The expanded build keeps its files in `saves\expanded-wagon\`. See the [save migration instructions](../README.md#saves-and-rollback) before moving any files. Keep the original save for use with unmodified builds.

The file stays at 65,536 bytes. Each profile bank starts at `0x400 + bank * 0x3C00`. The addon uses the 28 reserved bytes at bank offset `0x414` in `PROFILE_ASSETS` and keeps the original checksum procedure.

| Relative byte range | Contents |
| --- | --- |
| 0–3 | ASCII `WGN` followed by version byte 1 |
| 4–7 | Four additional player IDs |
| 8–23 | Four 32-bit flags in little-endian order |
| 24–27 | Four additional reserve references, encoded as control slot plus one, with zero for empty |

The reader also accepts original records without the marker. It moves existing rear guests to the extra guest positions and leaves regular members in their original slots. Stock readers cannot restore the extended lineup.

## Remaining playthrough checks

- Follow each original wedding route, both children joining, the separation and reunion, the ending and postgame recruitment without using the test harness.
- Exercise shop purchases and sales, party changes at the tavern, monster storage and retrieval, and church services through their normal dialogue with a full party. Check a displaced monster's inventory after retrieval.
- Check wagon-restricted areas, long localized names outside English, and guest sprites during scripted scenes. The automated checks verify the two guest records, not simultaneous rendering of two followers.
