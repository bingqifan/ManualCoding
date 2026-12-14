<!-- Created by Fanbingqi at 2026-12-14T11:45:43+08:00 -->
# ManualCoding

This project follows [the original checklist](CHECKLIST.md) from CareerSystem/01-编程技术点/CPP手写恢复练习.md. The following constraints apply to every exercise, assistant and retry.

本项目将 [原始清单](CHECKLIST.md) 作为 42 道 C++17 手写恢复练习的约束。所有助手在首次练习和每次重练时都遵循以下规则。

1. The learner writes each solution by hand from a blank file. The assistant may create a header-only blank attempt, maintain tools and tests, explain a diagnostic or clarify the contract. The assistant keeps solutions, pseudocode, prior attempts and AI completions out of the first attempt and all fresh retries. Only an explicit learner request after their attempt opens a code review. The learner owns every edit to solution.cpp and every self-assessment.

   学习者从空白文件独立手写。助手只创建带署名和时间的空文件、维护工具和测试、解释诊断或澄清题意。助手在独立尝试和重练时禁止提供实现、伪代码、历史答案或 AI 补全。学习者尝试后明确要求评审时，助手才评审相应代码。学习者本人修改题解和填写自评。

2. The learner first tries the exercise, then compiles and tests it. A stuck learner may consult API documentation, close it and start a fresh attempt. The learner records recall gaps separately from conceptual errors. Every new attempt keeps earlier files intact.

   学习者先独立作答，再编译验证。遇到卡点时，学习者可查阅 API 文档，关闭资料后新建一次练习重新写。复盘分别记录 API 回忆困难和概念错误。每次重练均保留旧题解、测试记录和笔记。

3. The default order follows the three priorities in CHECKLIST.md. The runner selects one exercise per build and keeps ASan with UBSan separate from TSan. Tests cover observable behavior. The learner also reviews normal, empty, minimal, repeated, extreme and large inputs, lifetimes and resource release. Concurrency reviews cover shared state, races, lost updates, deadlock, wakeups, shutdown and joins.

   默认顺序遵循清单的三级优先级。每次构建只选一道题，ASan 与 UBSan 组合运行，TSan 独立运行。测试验证可观察行为。学习者另行检查常规、空、最小、重复、极值和大规模输入，以及生命周期和资源释放。并发题还检查共享状态、竞态、丢失更新、死锁、唤醒、退出和线程回收。

4. A test pass describes one saved revision. Only the learner assesses independent recall, success after reading documentation, and ability to explain APIs, lifetime, complexity and boundaries. Agents preserve the exercise contract and report missing coverage honestly.

   测试通过只说明某次保存的代码通过了相应检查。学习者亲自评估独立完成、查阅后完成、讲清 API、生命周期、复杂度与边界的能力。助手保留原题要求并说明验证范围。

5. Both repositories stay private. Before pushing, the agent fetches each configured target, checks for divergence, uses a normal push and verifies each main ref. The agent keeps credentials outside this repository.

   两个仓库均保持私有。助手在推送前分别抓取各目标、检查分歧，普通推送后逐端核验 main。助手在仓库外管理凭证。
