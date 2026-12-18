# Created by Fanbingqi at 2026-12-14T12:08:08+08:00
"""Archive one saved attempt by Shanghai date. Only an explicit submission uses Git."""
from datetime import datetime
import fcntl
import os
from pathlib import Path
import re
import subprocess
import tempfile
from zoneinfo import ZoneInfo

from . import sync_forgejo as remote

SHANGHAI = ZoneInfo("Asia/Shanghai")
ATTEMPT_FILES = ("solution.cpp", "solution.h", "run.cpp", "review.md")
FILES = (*ATTEMPT_FILES, "results.tsv")


def archive(src, *, submit=False, now=None):
    attempt = src.parent
    root = attempt.parents[2]
    if not re.fullmatch(r"\d{8}-\d{6}-\d{6}", attempt.name):
        raise SystemExit("Invalid attempt timestamp / 练习目录的时间戳无效")
    date = (now or datetime.now(SHANGHAI)).astimezone(SHANGHAI).date().isoformat()
    folder = root / "daily" / date / attempt.parent.name / attempt.name
    if folder.resolve() != folder:
        raise SystemExit("The daily directory must stay inside the project. 归档目录须位于项目内。")
    # VS Code can save multiple tabs together. Serialize copies and keep Git out of autosaves.
    lock = os.open(attempt, os.O_RDONLY)
    try:
        fcntl.flock(lock, fcntl.LOCK_EX)
        folder.mkdir(parents=True, exist_ok=True)
        paths = []
        with tempfile.TemporaryDirectory(dir=folder) as tmp:
            for name in FILES:
                source, dest = attempt / name, folder / name
                if source.is_symlink() or dest.is_symlink():
                    raise SystemExit(f"Unexpected symbolic link / 练习文件是符号链接 · {name}")
                if not source.is_file():
                    continue
                data = source.read_bytes()
                if not dest.exists() or dest.read_bytes() != data:
                    staged = Path(tmp) / name
                    staged.write_bytes(data)
                    staged.replace(dest)
                paths.extend([str(source.relative_to(root)), str(dest.relative_to(root))])
        print(f"SAVED · {folder.relative_to(root)}", flush=True)
        if submit:
            commit(root, paths, f"Save exercise {attempt.parent.name} for {date}")
    finally:
        os.close(lock)

    if submit:
        # Network latency must never block the next local autosave.
        remote.submit_main()


def commit(root, paths, message):
    def git(*args):
        return subprocess.check_output(["git", "--literal-pathspecs", *args], cwd=root,
                                       text=True).strip()

    if git("rev-parse", "--show-toplevel") != str(root) or git("branch", "--show-current") != "main":
        raise SystemExit("Local archive saved. Submission requires ManualCoding main. 本地已归档，提交需要项目的 main 分支。")
    if git("diff", "--cached", "--name-only", "--", *paths):
        raise SystemExit("This attempt has staged edits. 当前练习已有暂存改动，工具已保留原有暂存内容。")
    if not git("status", "--porcelain", "--", *paths):
        print("UNCHANGED · 当前版本已提交，工具将核对远端并重试同步。", flush=True)
        return
    # --only excludes unrelated staged edits. Intent-to-add makes new files selectable.
    git("add", "--intent-to-add", "--", *paths)
    git("commit", "--only", "-m", message, "--", *paths)
    print("COMMITTED ·", git("rev-parse", "--short", "HEAD"), flush=True)
