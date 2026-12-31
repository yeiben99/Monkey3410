"""Reproduce the Java failure on a specific key route. Use only local JARs."""
import os
from pathlib import Path
import subprocess
import tempfile

Path("qa").mkdir(exist_ok=True)
with tempfile.TemporaryDirectory(dir="qa", prefix="castle15-") as work:
    classes = Path(work).resolve()
    subprocess.run(["javac", "--release", "17", "-encoding", "UTF-8", "-d", classes,
                    *Path("src").rglob("*.java"), "test/Castle15.java"], check=True)
    for version in ("1.03", "1.06"):
        jar, = Path("../..").glob(f"*unkiki*v{version} *packn*/Munkiki.jar")
        profile = classes / ("castle15-" + version)
        for args in ([], ["resume"]):
            subprocess.run(["java", "-cp", classes, "Castle15", version, jar, *args],
                       env=dict(os.environ, APPDATA=str(profile)), check=True, timeout=30)
