// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

class Player {
public:
    Player(int id, int score);
    int id() const;
    int score() const;
    void setScore(int);

private:
    int id_;
    int score_;
};
