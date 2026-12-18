<!-- Created by Fanbingqi at 2026-12-14T11:49:46+08:00 -->
# 01 · Const references / const 与引用

函数通过常量引用接收容器并返回元素总和。空容器的结果为 0，结果可能超出 int 范围。

The test uses the following public interface. The learner supplies the headers and implementation. The runner supplies main.

测试调用下列公开接口。学习者自行编写头文件引用和实现，运行器提供 main。

~~~cpp
long long sum(const std::vector<int>&);
~~~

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
