"""Compare a checkout to HEAD plus a recorded patch, independent of diff formatting."""
import os
from pathlib import Path
import subprocess
import tempfile


def verify_patch(source, patch):
    with tempfile.TemporaryDirectory(prefix="he-man-index-") as temp:
        env = os.environ | {"GIT_INDEX_FILE": str(Path(temp) / "index")}
        for args in (("read-tree", "HEAD"), ("apply", "--cached", str(patch)),
                     ("diff", "--exit-code", "--no-ext-diff")):
            subprocess.run(["git", "-C", str(source), *args], env=env, check=True)
    untracked = subprocess.check_output(
        ["git", "-C", str(source), "ls-files", "--others", "--exclude-standard"], text=True)
    if untracked.strip():
        raise RuntimeError("Unexpected files in patched OpenFHE checkout")
