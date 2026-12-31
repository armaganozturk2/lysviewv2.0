"""From the source root, run python3 tests/handoff.py (C11, C++17, ASan/UBSan).

The clock, system UI, phone, and all device I/O are synthetic.
No firmware or target SDK needed.
"""
import os
from pathlib import Path
import re
from subprocess import run
import sys
from tempfile import TemporaryDirectory


def prepare(folder):
    # Match the host-side extraction approach in tests/resume.py. Compile the
    # actual worker, final confirmation and layout methods against fake I/O.
    car = Path("view/carplay.c").read_text()
    shell = Path("view/shell.cpp").read_text()
    enums = re.findall(r"^enum \{ (?:SAID_CAMERA|OWNER_CAR).*?};", car, re.M)
    if len(enums) != 2:
        raise RuntimeError("Could not locate status and owner definitions")
    start = car.index("static HvBox journal;")
    worker = car.index("static DWORD worker(void *unused)\n{", start)
    end = car.index("\n}", worker) + 2
    (folder / "status.inc").write_text("\n".join(enums))
    (folder / "confirm.inc").write_text(car[start:worker])
    (folder / "worker.inc").write_text(car[worker:end])

    def method(name):
        pos = shell.index("  " + name + "(")
        return shell[pos:shell.index("\n  }", pos) + 4]

    names = ["bool canPresent", "void applyLayout", "void place",
             "void presentWindow", "void render", "void retryTile", "void comeBack"]
    (folder / "layout.inc").write_text("\n".join(map(method, names)))


def main():
    with TemporaryDirectory() as tmp:
        folder = Path(tmp)
        prepare(folder)
        flags = ["-Iview", "-I" + tmp, "-O1", "-g", "-fsanitize=address,undefined",
                 "-fno-sanitize-recover=all"]
        if sys.platform.startswith("linux"):
            flags.append("-no-pie")
        for compiler, standard, source in [
            (os.getenv("CC", "cc"), "-std=c11", "tests/handoff_worker.c"),
            (os.getenv("CXX", "c++"), "-std=c++17", "tests/handoff_layout.cpp"),
        ]:
            exe = folder / "sim"
            run([compiler, standard, *flags, source, "-o", str(exe)], check=True)
            run([str(exe)], check=True)


if __name__ == "__main__":
    main()
