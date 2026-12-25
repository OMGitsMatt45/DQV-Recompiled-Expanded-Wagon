"""Run isolated wagon tests on the player's packed DQV Windows build."""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

TEAM = [1, 4, 9, 10, 13, 14, 19, 11, 12, 214, 142, 145]
PARTY = "310:" + ",".join(f"{ctrl}@26" for ctrl in TEAM)
BATTLE = "550:btl_pl_d:1*1"
ATTACK = ",".join(f"{frame}:1" for frame in range(760, 1860, 39))
QUICK = ("560:1024,610:32,640:64,680:1,715:64,750:64,785:16,820:1,"
         "890:1,960:1,1030:1,1100:1,1170:1,1240:1")
FORMATION = ("910:16,945:1,985:16,1020:1,1060:128,1090:32,1130:1,"
             "1170:1,1210:1,1250:1")
PATTERN = re.compile(r"^Roster (\d+) outside=(\d+) inside=(\d+) guests=(\d+)(.*)$", re.M)


def run(exe, end, snapshots, **settings):
    env = {k: v for k, v in os.environ.items() if not k.startswith("DQV_")}
    settings.update(END=end, ROSTER=snapshots, HIDDEN=1)
    env.update({"DQV_" + k: str(v) for k, v in settings.items()})
    subprocess.run([str(exe)], cwd=exe.parent, env=env, check=True, timeout=180)
    journal = exe.parent / "saves" / "expanded-wagon" / "journal.txt"
    text = journal.read_text(errors="replace")
    assert f"Harness end, frame {end}" in text
    out = {}
    for frame, active, inside, guests, members in PATTERN.findall(text):
        rows = [tuple(map(int, member.split(":"))) for member in members.split()]
        counts = int(active), int(inside), int(guests)
        assert len(rows) == sum(counts)
        out[int(frame)] = counts, rows
    return out, text


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("exe", type=Path, help="packed dist/DragonQuestV.exe")
    parser.add_argument("--exp", type=int, default=1, choices=(1, 2, 4, 8, 16, 32, 64),
                        help="also test the Debug Addon XP multiplier")
    args = parser.parse_args()
    if not __debug__:
        parser.error("Run Python without optimization so assertions stay enabled.")
    if not args.exe.is_file():
        parser.error("Provide the packed executable created by build.bat")
    with tempfile.TemporaryDirectory(prefix="dqv-wagon-") as tmp:
        exe = Path(tmp) / "DragonQuestV.exe"
        shutil.copyfile(args.exe, exe)
        saves = exe.parent / "saves" / "expanded-wagon"
        saves.mkdir(parents=True)
        common = dict(START="180:3:cdf1a", WAGON=4, PARTY=PARTY)
        if args.exp != 1:
            (saves / "settings.ini").write_text(f"cheatExpMultiplier={args.exp}\n")
        log, text = run(exe, 1920, "525,1900", **common, BATTLE_WITH=BATTLE,
                        WEAK=1, PRESS=ATTACK)
        assert "Scene 5," in text and text.count("Scene 4,") >= 2
        assert log[525][0] == log[1900][0] == (4, 8, 0)
        assert [i for i, _, _ in log[525][1]] == TEAM
        assert [i for i, _, _ in log[1900][1]] == TEAM
        assert all(end[2] - start[2] == 2 * args.exp
                   for start, end in zip(log[525][1], log[1900][1]))
        print(f"All 12 received {2 * args.exp} XP.", flush=True)
        log, _ = run(exe, 1320, "525,1319", **common, BATTLE_WITH=BATTLE, PRESS=FORMATION)
        assert [i for i, _, _ in log[1319][1]][:4] == [145, 142, 214, 12]
        assert sorted(log[525][1]) == sorted(log[1319][1])
        print("Slots 12, 11, 10, 9 moved to the front.", flush=True)
        log, text = run(exe, 1280, "355,400,401,1220", START=common["START"],
                        PARTY=PARTY + ",22,8,15", WAGON=1, SPLIT_TEST=400, PRESS=QUICK)
        assert "Harness party rejected 22" in text
        assert log[355][0] == (1, 11, 2) and log[400][0] == (1, 0, 0)
        assert [i for i, _, _ in log[355][1]] == TEAM + [8, 15]
        assert log[355] == log[401] == log[1220]
        data = (saves / "dqv_eur.sav").read_bytes()
        assert len(data) == 65536
        start = 0x400 + 3 * 0x3c00
        assert data[start + 0x414:start + 0x418] == b"WGN\x01"
        resumed, text = run(exe, 995, "750,980", PART="100:title",
                            PRESS="300:1,421:128,470:1,547:1,625:1")
        assert "Scene 4," in text and log[355] == resumed[980]
        print("Full party, extra join rejection, two guests, split and quick resume passed.")


if __name__ == "__main__":
    main()
