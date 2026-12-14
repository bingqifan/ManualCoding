<!-- Created by Fanbingqi at 2026-12-14T11:52:41+08:00 -->
# ManualCoding · C++17 手写练习

[Exercise 01](attempts/01/20261214-114946-225349/review.md) gives the task and the public interface. In VS Code, you write the headers and implementation in [solution.cpp](attempts/01/20261214-114946-225349/solution.cpp). The test supplies `main`. With that source tab active, **⌘⇧B** compiles and checks just that attempt.

[第 01 题](attempts/01/20261214-114946-225349/review.md) 写明了题意和接口。你在 VS Code 的 [solution.cpp](attempts/01/20261214-114946-225349/solution.cpp) 里手写头文件引用和实现。测试提供 `main`。当这个源文件处于活动状态时，**⌘⇧B** 只编译并验证这一次练习。

## VS Code

The project uses Apple Clang, Python 3.9+ and the installed clangd and Microsoft C/C++ extensions. The workspace turns off automatic C++ suggestions and inline completions. **Terminal → Run Task…** lists the following tasks under `Practice`.

项目使用 Apple Clang、Python 3.9 及以上版本、clangd 和 Microsoft C/C++ 扩展。工作区关闭了 C++ 自动提示和行内补全。VS Code 的**终端 → 运行任务…** 菜单在 `Practice` 下列出以下任务。

| Task / 任务 | Behavior / 用途 |
| --- | --- |
| 继续或开始 | VS Code opens the latest attempt or creates the first one. / VS Code 打开指定题号最近一次练习，首次练习时创建空白文件。 |
| 空白重练 | VS Code opens a fresh attempt for that number. / VS Code 为同一题号新建独立目录，保留所有旧记录。 |
| 编译并验证 | Clang builds the active solution and runs its checks. / Clang 编译当前题解并运行该题测试。 |
| ASan + UBSan | Clang checks memory access and undefined behavior. / Clang 检查内存访问和未定义行为。 |
| TSan | Clang checks for data races in a separate build. / Clang 单独构建并检测数据竞争。 |
| 今日建议 | The runner suggests the first pending exercise and the oldest passed attempt for review. / 运行器按清单优先级推荐第一道待练题，并建议重练最早通过的题目。 |
| 题目与进度 | The runner shows all 42 topics, attempt counts and latest results. / 运行器显示 42 道题的主题、练习次数和最近结果。 |
| 历史记录 | The runner lists paths and results for one exercise. / 运行器列出指定题目的历次路径和结果。 |

## Practice records / 练习记录

Each folder under `attempts/NN/` holds one attempt. The runner appends the time, mode, result and revision fingerprint to `results.tsv`. A change to the saved source or tests marks the result `EDITED`. Each run gets a temporary directory and a 20-second execution limit. The terminal shows the failed expression or compiler diagnostic.

`attempts/题号/` 下每个时间戳目录保存一次练习。运行器在 `results.tsv` 追加时间、检查模式、结果和版本指纹。源码或测试变化后，进度显示 `EDITED`。每次运行使用独立临时目录，程序运行时限为 20 秒。终端显示失败的断言或编译诊断。

You record your reasoning and self-assessment in `review.md`. A passing test checks the cases in that file's corresponding test driver. You assess your choice of API, complexity, ownership and synchronization separately. After looking up an API, you can close the reference and choose **空白重练**.

你在 `review.md` 记录题解思路和自评。测试通过代表当前代码通过了该题的用例。你还需要自行检查 API 选择、复杂度、所有权和同步方式。查阅 API 后，你可以关闭资料，选择**空白重练**。

## Terminal / 终端

The examples below show the equivalent commands for exercise 01. The last command creates a new attempt.

以下命令展示第 01 题的终端操作，最后一条会创建新练习。

~~~sh
python3 practice.py today
python3 practice.py list
python3 practice.py start 1 --open
python3 practice.py check attempts/01/20261214-114946-225349/solution.cpp
python3 practice.py history 1
python3 practice.py new 1 --open
~~~

## Private sync / 私有同步

Local practice saves files immediately. Git sync transfers commits. GitHub is the primary remote. When local Forgejo returns, `python3 tools/sync_forgejo.py` verifies private access, fetches both repositories and configures two push URLs on `origin`. Subsequent pushes use `git fetch --all` followed by a history check and one `git push origin main`. Each server accepts or rejects the push separately.

每次练习的文件保存在本地，Git 同步已提交的版本。GitHub 是主远端。本机 Forgejo 恢复后，`python3 tools/sync_forgejo.py` 核实私有权限、抓取两个仓库并为 `origin` 配置两个推送地址。之后每次先执行 `git fetch --all` 并核对历史，再用一次 `git push origin main` 推送。两台服务器分别返回推送结果。

[Checklist / 原始清单](CHECKLIST.md) · [Project rules / 项目约束](AGENTS.md)
