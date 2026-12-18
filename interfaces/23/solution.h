// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

#include <memory>
#include <utility>

struct Player {
    int id;
};

struct Owner {
    std::shared_ptr<Player> player;
};

std::pair<Owner, Owner> owners(int id);
