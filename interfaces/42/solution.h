// Created by Fanbingqi at 2026-12-17T11:17:27+08:00
#pragma once

enum class State { Disconnected, Connected, Closing };
enum class Event { Connect, Close, Closed };

class Connection {
public:
    Connection();
    State state() const;
    bool on(Event);

private:
    State state_;
};
