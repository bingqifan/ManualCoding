# Created by Fanbingqi at 2026-12-14T11:49:39+08:00
"""C++17 practice. Each directory belongs to a single handwritten attempt."""
import argparse
from datetime import datetime
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import tempfile

from tools.daily import ATTEMPT_FILES, SHANGHAI, archive

ROOT = Path(__file__).resolve().parent
ATTEMPTS = ROOT / "attempts"
HEADER_INCLUDE = '#include "solution.h"'
ORDER = [*range(1, 18), *range(19, 23), *range(27, 36), 18,
         *range(23, 27), *range(36, 39), *range(39, 43)]
MODES = {"normal": [], "asan": ["-fsanitize=address,undefined", "-fno-sanitize-recover=all"],
         "tsan": ["-fsanitize=thread"]}


def test_path(n):
    return ROOT / "tests" / f"{n:02}.cpp"


def question(n):
    # The driver describes the tested calls. The local header also declares class storage.
    title, goal, api = test_path(n).read_text().splitlines()[1:4]
    return title[3:], goal[3:], api[3:]


def history(n):
    return sorted((ATTEMPTS / f"{n:02}").glob("*/solution.cpp"))


def create_example(folder):
    # Exclusive creation protects handwritten examples, including those from older attempts.
    stamp = datetime.now().astimezone().isoformat(timespec="seconds")
    with (folder / "run.cpp").open("x") as out:
        out.write(f"// Created by Fanbingqi at {stamp}\n" + """#include "solution.cpp"
#include <iostream>

int main() {
}
""")


def create(n):
    now = datetime.now(SHANGHAI)
    stamp = now.isoformat(timespec="seconds")
    title, goal, _ = question(n)
    template = ROOT / "interfaces" / f"{n:02}" / "solution.h"
    declarations = template.read_text().split("\n", 1)[1]
    folder = ATTEMPTS / f"{n:02}" / now.strftime("%Y%m%d-%H%M%S-%f")
    folder.mkdir(parents=True, exist_ok=False)
    src = folder / "solution.cpp"
    # Each retry owns its declarations. Resuming an attempt never refreshes its files.
    banner = f"// Created by Fanbingqi at {stamp}\n"
    (folder / "solution.h").write_text(banner + declarations)
    src.write_text(f"{banner}{HEADER_INCLUDE}\n\n")
    create_example(folder)
    (folder / "review.md").write_text(f"""<!-- Created by Fanbingqi at {stamp} -->
# {n:02} · {title}

{goal}

The [header](solution.h) declares the API. You write the implementation in [solution.cpp](solution.cpp). The test driver supplies main() and the cases.

[头文件](solution.h) 已声明本题的接口。你在 [solution.cpp](solution.cpp) 中手写实现。测试程序提供 main() 和用例。

## Self-assessment / 自评

- [ ] I wrote a working solution independently. 我独立写出了可运行的实现。
- [ ] I succeeded after consulting documentation. 我查阅资料后独立完成了实现。
- [ ] I can explain the API, lifetime, complexity and boundaries. 我能讲清 API、生命周期、复杂度和边界。
- [ ] I can repeat this from a blank file. 我下次能从空白文件独立重写。

## My notes / 我的记录

- APIs I looked up / 我查阅的 API
- Compiler or runtime issues / 我遇到的编译或运行问题
- Boundary cases / 我验证的边界条件
- Memory and thread checks / 我检查的资源释放、竞态和退出行为
- My reasoning and next attempt / 我的题解思路和下次练习重点

""".rstrip() + "\n")
    return src


def digest(n, src):
    content = hashlib.sha256()
    paths = [src, test_path(n), ROOT / "tests/check.hpp"]
    # A saved declaration can change the build even when solution.cpp is unchanged.
    header = src.with_name("solution.h")
    if header.is_file():
        paths.append(header)
    for path in paths:
        content.update(hashlib.sha256(path.read_bytes()).digest())
    return content.hexdigest()


def status(n, src):
    log = src.with_name("results.tsv")
    if not log.exists():
        return "OPEN"
    record = log.read_text().splitlines()[-1].split("\t")
    if len(record) != 4 or digest(n, src) != record[3]:
        return "EDITED"
    return record[2]


def last_pass(entries):
    # Completion belongs to the exercise. A retry or an edit only changes its own status.
    latest = None
    for src in entries:
        log = src.with_name("results.tsv")
        if not log.is_file():
            continue
        for row in log.read_text().splitlines():
            fields = row.split("\t")
            if len(fields) == 4 and fields[2] == "PASS" and fields[1] in MODES:
                latest = max(latest or "", fields[0])
    return latest


def today(open_editor=False):
    pending, passed = [], []
    for n in ORDER:
        stamp = last_pass(history(n))
        if stamp:
            passed.append((stamp, n))
        else:
            pending.append(n)
    print(f"Ever passed / 历史已通过 {len(passed)}/{len(ORDER)}")
    if open_editor:
        n = pending[0] if pending else min(passed)[1]
        prefix = datetime.now(SHANGHAI).strftime("%Y%m%d-")
        current = [src for src in history(n) if src.parent.name.startswith(prefix)]
        return show_attempt(n, current[-1] if current else create(n), True)
    if pending:
        n = pending[0]
        action = "Resume / 继续" if history(n) else "New / 新题"
        print(f"{action}  {n:02}  {question(n)[0]}  ·  python3 practice.py start {n}")
    if passed:
        n = min(passed)[1]
        print(f"Review / 重练  {n:02}  {question(n)[0]}  ·  python3 practice.py new {n}")


def attempt_file(active):
    active = active.resolve()
    src = active.with_name("solution.cpp")
    if (active.name not in ATTEMPT_FILES or not active.is_file()
            or src.parent.parent.parent != ATTEMPTS or src.is_symlink() or not src.is_file()
            or src.parent.parent.name not in {f"{n:02}" for n in ORDER}):
        raise SystemExit("The active tab must belong to an attempt. 当前标签页须为练习目录中的 solution.cpp、solution.h、run.cpp 或 review.md。")
    return src


def build_and_run(inputs, mode):
    # Isolate file exercises and rebuild every time so a failed compile cannot run stale code.
    with tempfile.TemporaryDirectory(prefix="manual-cpp-") as tmp:
        binary = Path(tmp) / "check"
        cmd = ["clang++", "-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-pthread",
               "-g", "-fno-omit-frame-pointer", *MODES[mode], *inputs, "-o", str(binary)]
        result = "COMPILE_ERROR"
        if subprocess.run(cmd, cwd=tmp).returncode == 0:
            env = dict(os.environ, TSAN_OPTIONS="halt_on_error=1")
            try:
                code = subprocess.run([binary], cwd=tmp, env=env, timeout=20).returncode
                result = "PASS" if code == 0 else "FAIL"
            except subprocess.TimeoutExpired:
                result = "TIMEOUT"
    return result


def run_example(src):
    example = src.with_name("run.cpp")
    if example.is_symlink():
        raise SystemExit("run.cpp must be a local file. run.cpp 须为本目录的普通文件。")
    if not example.exists():
        create_example(src.parent)
    archive(src)
    print(f"RUN · {example.relative_to(ROOT)} · 你可以在 run.cpp 的 main() 中手写调用示例。", flush=True)
    result = build_and_run([str(example)], "normal")
    # A successful personal example must never advance the exercise's test progress.
    print("RUN OK" if result == "PASS" else f"RUN {result}")
    return int(result != "PASS")


def run_cases(src, mode):
    n = int(src.parent.parent.name)
    title, _, api = question(n)
    print(f"{n:02} · {title} · {mode} · {src.relative_to(ROOT)}\n"
          f"main() · {test_path(n).relative_to(ROOT)}\nAPI · {api}", flush=True)
    if not any(line.strip() not in ("", HEADER_INCLUDE) and not line.lstrip().startswith("//")
               for line in src.read_text().splitlines()):
        raise SystemExit("The attempt is blank. 这次练习仍为空白，保存手写代码后即可验证。")
    revision = digest(n, src)
    result = build_and_run(["-include", str(src), str(test_path(n))], mode)
    if digest(n, src) != revision:
        result = "EDITED"
    stamp = datetime.now().astimezone().isoformat(timespec="seconds")
    log = src.with_name("results.tsv")
    with log.open("a") as out:
        if out.tell() == 0:
            out.write(f"# Created by Fanbingqi at {stamp}\n# time\tmode\tresult\tsha256\n")
        out.write(f"{stamp}\t{mode}\t{result}\t{revision}\n")
    archive(src)
    print(f"{result} · {log.relative_to(ROOT)}")
    return int(result != "PASS")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest="action", required=True)
    commands.add_parser("today").add_argument("--open", action="store_true")
    commands.add_parser("list")
    for name in ("start", "new", "history"):
        command = commands.add_parser(name)
        command.add_argument("number", type=int, choices=range(1, 43))
        if name != "history":
            command.add_argument("--open", action="store_true")
    run = commands.add_parser("run")
    run.add_argument("file", type=Path)
    run.add_argument("--custom", action="store_true", help=argparse.SUPPRESS)
    for action in ("save", "submit"):
        commands.add_parser(action).add_argument("file", type=Path)
    verify = commands.add_parser("check")
    verify.add_argument("file", type=Path)
    verify.add_argument("--mode", choices=MODES, default="normal")
    args = parser.parse_args()
    if args.action == "today":
        return today(args.open)
    if args.action in ("save", "submit"):
        try:
            return archive(attempt_file(args.file), submit=args.action == "submit")
        except subprocess.CalledProcessError as error:
            raise SystemExit(f"Git sync stopped ({error.cmd[0]}, {error.returncode}). "
                             "同步中止，本地归档保留。工具会在下次提交时重新核对历史。")
        except OSError as error:
            raise SystemExit(f"Save or sync failed / 保存或同步失败 · {error}")
    if args.action == "run":
        src = attempt_file(args.file)
        return run_example(src)
    if args.action == "check":
        return run_cases(attempt_file(args.file), args.mode)
    if args.action == "list":
        for n in ORDER:
            entries = history(n)
            state = status(n, entries[-1]) if entries else "-"
            completion = "已通过" if last_pass(entries) else "待通过"
            print(f"{n:02}  {completion}  最新 {state:14} {len(entries):3}  {question(n)[0]}")
        return
    n = args.number
    entries = history(n)
    if args.action == "history":
        print(f"{n:02} · {question(n)[0]} · {len(entries)}")
        for src in entries:
            print(status(n, src), src.relative_to(ROOT))
        return
    src = entries[-1] if args.action == "start" and entries else create(n)
    return show_attempt(n, src, args.open)


def show_attempt(n, src, open_editor):
    print(*question(n), src.relative_to(ROOT), sep="\n", flush=True)
    if open_editor:
        code = shutil.which("code") or "/Applications/Visual Studio Code.app/Contents/Resources/app/bin/code"
        tabs = [src.with_name("review.md"), src.with_name("solution.h"), src]
        subprocess.run([code, "--reuse-window", *(str(tab) for tab in tabs if tab.is_file())],
                       check=True)


if __name__ == "__main__":
    raise SystemExit(main())
