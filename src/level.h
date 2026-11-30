#pragma once
#include "map.h"
#include <utility>
#include <vector>

// A village's gift to whoever visits it first: a permanent stat boost, or a reforged weapon (+Mt).
struct Village {
    int x, y;
    std::string gift;       // shown when received, e.g. "Energy Ring"
    int stat = -1;          // index into kStatMembers to raise, or -1 to reforge the visitor's weapon
    int amount = 2;
    std::string villager;   // what the villager says on opening the gates
};

struct Level {
    Map map;
    std::vector<Unit> units;                 // everyone but the player's army
    std::vector<std::pair<int, int>> starts;  // deployment tiles for the player's army, in roster order
    std::string name, objective;
    std::vector<Village> villages;
    std::vector<Line> intro;  // story shown before the first player phase
};

constexpr int kChapterCount = 5;

std::vector<Unit> startingRoster();  // the player's army at the start of the campaign
Level makeLevel(int chapter);
