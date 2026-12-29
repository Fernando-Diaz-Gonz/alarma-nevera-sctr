"""Compila y ejecuta las pruebas de la lógica en el PC.

Usa GCC si está instalado; en Windows, si no lo está, usa el de WSL.
"""
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = "build/tests/test_alarm"

COMPILE = ["gcc", "-std=c11", "-Wall", "-Wextra", "-Werror", "-Iinclude",
           "src/alarm.c", "src/door.c", "tests/test_alarm.c", "-o", OUT]


def main():
    if shutil.which("gcc"):
        prefix = []
        program = str(ROOT / OUT)
    elif shutil.which("wsl"):
        prefix = ["wsl", "--"]
        program = "./" + OUT
    else:
        print("No se encuentra GCC (ni WSL).")
        return 1

    (ROOT / OUT).parent.mkdir(parents=True, exist_ok=True)
    result = subprocess.run(prefix + COMPILE, cwd=ROOT)
    if result.returncode != 0:
        print("Error al compilar las pruebas.")
        return result.returncode
    return subprocess.run(prefix + [program], cwd=ROOT).returncode


if __name__ == "__main__":
    sys.exit(main())
