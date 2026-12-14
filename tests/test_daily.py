# Created by Fanbingqi at 2026-12-14T12:09:20+08:00
"""Targeted daily archive and submission tests with disposable Git repositories."""
from datetime import datetime
from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch

from tools import daily, sync_forgejo as remote


class DailyPractice(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="practice repo ")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve() / "project"
        self.src = self.root / "attempts/01/20261214-151515-123456/solution.cpp"
        self.src.parent.mkdir(parents=True)
        self.header = "// Created by Fanbingqi at " + datetime.now().astimezone().isoformat()
        self.src.write_text(self.header)
        self.before = datetime.fromisoformat("2026-12-14T15:59:59+00:00")
        self.after = datetime.fromisoformat("2026-12-14T16:00:00+00:00")

    def test_midnight_keeps_yesterday_and_updates_today(self):
        daily.archive(self.src, now=self.before)
        self.src.write_text(self.header + "\n// next day")
        daily.archive(self.src, now=self.after)
        self.src.write_text(self.header + "\n// later edit")
        daily.archive(self.src, now=self.after)
        versions = sorted(self.root.glob("daily/*/01/*/solution.cpp"))
        self.assertEqual([v.relative_to(self.root).parts[1] for v in versions],
                         ["2026-12-14", "2026-12-15"])
        self.assertEqual([v.read_text() for v in versions], [self.header, self.src.read_text()])

    def test_retries_and_unrelated_files_are_separate(self):
        other = self.src.parent.with_name("20261214-152020-123456") / self.src.name
        other.parent.mkdir()
        other.write_text(self.header + "\n// retry")
        self.src.with_name("extra.txt").write_text(self.header)
        for src in (self.src, other):
            daily.archive(src, now=self.before)
        self.assertEqual(sorted(p.read_text() for p in self.root.glob("daily/*/01/*/*")),
                         [self.header, other.read_text()])

    def test_symlink_cannot_import_files(self):
        self.src.with_name("run.cpp").symlink_to(self.src)
        with self.assertRaises(SystemExit):
            daily.archive(self.src)

    def init_git(self):
        origin = self.root.parent / "origin.git"
        config = patch.multiple(remote, ROOT=self.root, GITHUB=str(origin),
                                FORGEJO=str(self.root.parent / "mirror.git"))
        config.start()
        self.addCleanup(config.stop)
        # Keep remote services out of the test. Fetch, commit, push and readback use real Git.
        privacy = patch.object(remote, "verify_private")
        privacy.start()
        self.addCleanup(privacy.stop)
        git = remote.git
        git("init", "-q", "-b", "main")
        git("config", "user.name", "Practice test")
        git("config", "user.email", "practice@example.invalid")
        git("config", "commit.gpgsign", "false")
        git("commit", "--allow-empty", "-m", "Initial")
        git("clone", "--bare", ".", str(origin))
        git("remote", "add", "origin", str(origin))
        return origin

    def test_submit_excludes_other_staged_changes_and_supports_dual_push(self):
        self.init_git()
        git = remote.git
        git("init", "--bare", "-b", "main", remote.FORGEJO)
        remote.sync()
        (self.root / "other.txt").write_text(self.header)
        git("add", "--", "other.txt")
        daily.archive(self.src, submit=True, now=self.before)
        head = git("rev-parse", "HEAD")
        self.assertEqual(git("diff", "--cached", "--name-only"), "other.txt")
        self.assertEqual(git("ls-tree", "-r", "--name-only", head).splitlines(), [
            "attempts/01/20261214-151515-123456/solution.cpp",
            "daily/2026-12-14/01/20261214-151515-123456/solution.cpp"])
        for name in ("origin", "forgejo"):
            self.assertEqual(remote.remote_sha(name), head)

    def test_retry_after_failed_fetch_reuses_local_commit(self):
        origin = self.init_git()
        offline = origin.rename(origin.with_name("offline.git"))
        with self.assertRaises(subprocess.CalledProcessError):
            daily.archive(self.src, submit=True, now=self.before)
        head = remote.git("rev-parse", "HEAD")
        offline.rename(origin)
        daily.archive(self.src, submit=True, now=self.before)
        self.assertEqual(remote.git("rev-parse", "HEAD"), head)
        self.assertEqual(remote.remote_sha("origin"), head)

    def test_unrelated_pending_commit_stays_local(self):
        self.init_git()
        before = remote.remote_sha("origin")
        (self.root / "other.txt").write_text(self.header)
        remote.git("add", "--", "other.txt")
        remote.git("commit", "-m", "Separate work")
        with self.assertRaises(SystemExit):
            daily.archive(self.src, submit=True, now=self.before)
        self.assertEqual(remote.remote_sha("origin"), before)
