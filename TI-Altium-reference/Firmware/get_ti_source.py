"""Fetch TIDA-010938 solution files from Texas Instruments under TI's terms."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from subprocess import check_output

BASE = "https://dev.ti.com/tirex/explore/content/C2000Ware_DigitalPower_SDK_5_06_00_00/"
SOLUTION = Path("solutions/tida_010938")
FILES = (
    "f28003x/ccs/sinv_f280039c_nonpowerSUITE.projectspec",
    "f28003x/sinv/stringINV.syscfg",
    "f28003x/sinv/stringINV_main.c",
    "f28003x/sinv/stringINV_settings.h",
    "source/sinv/include/stringINV.h",
    "source/sinv/include/stringINV_dcdc_mppt.h",
    "source/sinv/source/stringINV.c",
    "source/debug/graph1.graphProp",
    "source/debug/graph2.graphProp",
    *(f"source/debug/Lab{i}.txt" for i in range(1, 12)),
)


def download(root, relative_path):
    path = SOLUTION / relative_path
    payload = check_output(["curl", "--fail", "--silent", "--show-error", "--location",
                            "--max-time", "30", "--retry", "2", BASE + path.as_posix()])
    if not payload or payload.lstrip().lower().startswith((b"<!doctype html", b"<html")):
        raise ValueError(f"TI returned an unexpected response for {path}")
    target = root / path
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(payload)
    return target


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, help="destination for the TI solution tree")
    args = parser.parse_args()
    with ThreadPoolExecutor(max_workers=5) as pool:
        for target in pool.map(lambda name: download(args.directory, name), FILES):
            print(target)


if __name__ == "__main__":
    main()
