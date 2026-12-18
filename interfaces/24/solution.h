// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <memory>

struct Child;

struct Parent {
    std::shared_ptr<Child> child;
};

struct Child {
    std::weak_ptr<Parent> parent;
};

std::shared_ptr<Parent> family();
