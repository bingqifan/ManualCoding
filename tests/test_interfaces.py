# Created by Fanbingqi at 2026-12-17T11:18:53+08:00
"""Check the attempt scaffolding without writing to the learner's workspace."""
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest


class AttemptInterfaces(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory(prefix="manual interfaces ")
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name).resolve()
        project = Path(__file__).resolve().parents[1]
        shutil.copyfile(project / "practice.py", self.root / "practice.py")
        for directory in ("interfaces", "tests", "tools"):
            shutil.copytree(project / directory, self.root / directory,
                            ignore=shutil.ignore_patterns("__pycache__"))

    def command(self, *args):
        return subprocess.run([sys.executable, "practice.py", *args], cwd=self.root,
                              capture_output=True, text=True)

    def attempt(self, action, number):
        result = self.command(action, str(number))
        self.assertEqual(result.returncode, 0, result.stderr)
        return self.root / result.stdout.splitlines()[-1]

    def test_declarations_match_driver_calls(self):
        # Each driver sees only its own exercise. Syntax checks need no solution bodies.
        for number in range(1, 43):
            with self.subTest(number=number):
                src = self.attempt("start", number)
                self.assertTrue(src.with_suffix(".h").is_file())
                self.assertEqual(src.read_text().splitlines()[1:], ['#include "solution.h"', ''])
                subprocess.run(["clang++", "-std=c++17", "-pthread", "-fsyntax-only",
                                "-pedantic-errors", "-include", str(src), f"tests/{number:02}.cpp"],
                               cwd=self.root, check=True)

    def test_scaffold_does_not_record_a_failed_attempt(self):
        src = self.attempt("new", 4)
        result = self.command("check", src.with_suffix(".h"))
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("blank", result.stderr)
        self.assertFalse(src.with_name("results.tsv").exists())

    def test_resume_and_retry_preserve_local_header(self):
        src = self.attempt("start", 2)
        header = src.with_suffix(".h")
        original = header.read_text().splitlines()[1:]
        with header.open("a") as out:
            out.write("// local change\n")
        self.assertEqual(self.attempt("start", 2), src)
        retry = self.attempt("new", 2)
        self.assertNotEqual(src.parent, retry.parent)
        self.assertEqual(retry.with_suffix(".h").read_text().splitlines()[1:], original)
        self.assertTrue(header.read_text().endswith("// local change\n"))

    def test_run_uses_personal_main_without_recording_progress(self):
        src = self.attempt("new", 1)
        example = src.with_name("run.cpp")
        self.assertIn("int main() {\n}", example.read_text())
        example.write_text(example.read_text().replace("main() {", 'main() { std::cout << "personal";'))
        result = self.command("run", src)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn("personal", result.stdout)
        self.assertFalse(src.with_name("results.tsv").exists())

    def test_pass_survives_failure_and_blank_retry(self):
        src = self.attempt("new", 1)
        driver = self.root / "tests/01.cpp"
        # A tiny independent driver isolates progress tracking from exercise content.
        title = "\n".join(driver.read_text().splitlines()[:4]) + "\n"
        driver.write_text(title + "int main() { return 0; }\n")
        with src.open("a") as out:
            out.write("static_assert(true);\n")
        src.with_name("run.cpp").write_text("int main() { return 1; }\n")
        self.assertEqual(self.command("check", src).returncode, 0)
        driver.write_text(title + "int main() { return 1; }\n")
        self.assertNotEqual(self.command("check", src).returncode, 0)
        self.assertIn("1/42", self.command("today").stdout)
        self.attempt("new", 1)
        self.assertIn("新题  02", self.command("today").stdout)
        self.assertIn("已通过  最新 OPEN", self.command("list").stdout.splitlines()[0])
