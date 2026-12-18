// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <memory>

std::unique_ptr<int> makeNumber(int);
std::unique_ptr<int> transfer(std::unique_ptr<int>);
