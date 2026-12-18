"""Проверка собранной программы без сторонних библиотек."""
import csv
import os
import subprocess
import tempfile
from pathlib import Path

root = Path(__file__).resolve().parents[1]
program = root / ("lab3.exe" if os.name == "nt" else "lab3")
checks = 0


def run(*args, data="", ok=True):
    global checks
    result = subprocess.run([program, *args], input=data, encoding="utf-8",
                            capture_output=True, timeout=15)
    assert (result.returncode == 0) == ok, (args, result.stderr)
    if not ok:
        assert result.stderr and not result.stdout
    checks += 1
    return result.stdout


with tempfile.TemporaryDirectory() as folder:
    source = Path(folder) / "test data.csv"
    target = Path(folder) / "sorted.csv"
    run("--generate", "500", "--out=" + str(source))
    rows = source.read_text().splitlines()
    assert len(rows) == 500
    assert all(len(row) == 9 for row in csv.reader(rows))
    assert run("-g", "0") == ""
    assert run("-s", data="") == ""

    for algorithm in ("gnome", "quick", "patience"):
        for order in ("A", "D"):
            run("-s", "-a", algorithm, "-t", order, "-i", source, "-o", target)
            result = target.read_text().splitlines()
            assert sorted(result) == sorted(rows)
            years = [int(row.split(",")[3]) for row in result]
            assert years == sorted(years, reverse=order == "D")

    table = run("-P", data=str(source) + "\n")
    assert len(table.splitlines()) == 501
    assert len(set(map(len, table.splitlines()))) == 1
    run("--print", "--in=" + str(source), "-o", target)
    assert table == target.read_text()

    a = 'ПИК,"Сокол, 1",0,2019,1,0,72,9,49.25'
    b = 'MR Group,Mitino,2,2024,1,1,30,5,53.00'
    assert run("-s", data=b + "\n" + a) == a + "\n" + b + "\n"
    assert run("--sort", "--type=desc", "--algorithm=quick",
               data=a + "\n" + b) == b + "\n" + a + "\n"
    source.write_text(b + "\n" + a, encoding="utf-8")
    run("-s", "--type=asc", "-i", source, "-o", source)
    assert source.read_text(encoding="utf-8") == a + "\n" + b + "\n"
    lines = run("-P", "-i", source).splitlines()
    assert len(set(map(len, lines))) == 1
    assert "YES" in lines[1] and "NO" in lines[1]

    for args in [(), ("-P", "-s"), ("-g", "-1"), ("-g", "1x"),
                 ("-g", "9" * 40), ("-g", "5", "-i", source), ("-s", "-i"),
                 ("--sort", "--type=up"), ("-s", "-a", "unknown"),
                 ("-P", "--out="), ("-s", "-i", str(source) + ".missing"),
                 ("-g", "1", "-o", folder)]:
        run(*args, ok=False)

    for bad in ["wrong", b + ",more", b.replace("2024", "024"),
                b.replace("2024", "02024"), b.replace("2,2024", "3,2024"),
                b.replace("30,5", "30,-1"), b.replace("30,5", "999999999999,5"),
                b.replace("53.00", "nan"), b.replace("53.00", "-12"),
                b.replace("Mitino", "a" * 64), "a" * 2000, '""' + b]:
        run("-s", "-o", target, data=a + "\n" + bad, ok=False)
        assert target.read_text() == table

print("CLI checks passed:", checks)
