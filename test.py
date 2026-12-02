"""Compile and exercise the read-only ZoneMinder event export."""
from pathlib import Path
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
DATA = """2 200 1000 4000
1 100 1000 2000
1 101 2600 4000
1 102 3000 3500
2 201 4000 5000
1 103 4060 5000
"""

with tempfile.TemporaryDirectory() as directory:
    tool = Path(directory) / "audit"
    subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra", "-Werror",
                    str(HERE / "event_gaps.cpp"), "-o", str(tool)], check=True)
    def run(data, tolerance="100"):
        return subprocess.run([str(tool), tolerance], input=data, text=True,
                              capture_output=True)
    completed = run(DATA)
    assert completed.returncode == 0, completed.stderr
    assert completed.stdout == (
        "monitor_id\tprevious_event\tnext_event\tgap_start_ms\tgap_end_ms\tgap_ms\n"
        "1\t100\t101\t2000\t2600\t600\n")
    assert run(DATA, "600").stdout.count("\n") == 1
    assert run("1 100 2000 1000\n").returncode == 2
    assert run("1 100 1000 2000\n2 100 1000 2000\n").returncode == 2
    assert run("1 100 1000 2000 broken\n").returncode == 2
    assert run("1 100 1000 2000\n", "-1").returncode == 2
print("PASS: two monitors, ordering, overlap, jitter threshold and malformed data")
