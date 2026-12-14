// Created by Fanbingqi at 2026-12-14T11:47:43+08:00
// Weak ownership / 弱引用
// Parent 持有 Child，Child 通过 weak_ptr 访问 Parent。函数创建并关联两个对象。
// struct Child; struct Parent { std::shared_ptr<Child> child; }; struct Child { std::weak_ptr<Parent> parent; }; std::shared_ptr<Parent> family();
#include "check.hpp"

int main() {
    auto p = family();
    CHECK(p && p->child && p->child->parent.lock() == p);
    auto c = p->child;
    std::weak_ptr<Child> watch = c;
    p.reset();
    CHECK(c->parent.expired());
    c.reset();
    CHECK(watch.expired());
}
