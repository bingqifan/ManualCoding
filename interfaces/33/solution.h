// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <mutex>

class Account {
public:
    explicit Account(int);
    int balance() const;

private:
    friend bool transfer(Account& from, Account& to, int amount);
    mutable std::mutex mutex_;
    int balance_;
};

bool transfer(Account& from, Account& to, int amount);
