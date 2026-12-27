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

// An enemy that enters the map at the start of the given turn's enemy phase (it acts from the next one).
struct Reinforcement {
    int turn;
    Unit unit;
};

struct Level {
    Map map;
    std::vector<Unit> units;                 // everyone but the player's army
    std::vector<std::pair<int, int>> starts;  // deployment tiles for the player's army, in roster order
    std::string name, objective;
    std::vector<Village> villages;
    std::vector<Line> intro;  // story shown before the first player phase
    std::vector<Reinforcement> reinforcements;
    int surviveTurns = 0;  // > 0: also won by holding out through this many turns
    int moveBonus = 0;     // low gravity: everyone moves this much further
    bool rout = false;     // won only by defeating every enemy, reinforcements included
    std::vector<Unit> joiners;  // join the army when the chapter starts (once; matched by name)
    std::vector<Line> outro;    // said after the chapter is won, before camp
    bool escape = false;        // won by Rowan reaching a stair, not by defeating the boss
    int deployMax = 0;          // > 0: pick at most this many of the army before the battle
    std::vector<Unit> finalForm;  // enters where the boss fell the first time; the chapter is won once it falls too
    std::vector<Line> riseTalk;   // said as finalForm enters
};

// Chapters are saved by number, so new ones are numbered from the end whatever part of the story they
// belong to; kPlayOrder says when each is played.
constexpr int kChapterCount = 17;
constexpr int kDrains = 13, kMire = 14, kIcyPeaks = 15, kCaldera = 16;
constexpr int kFinale = 12;
constexpr int kPlayOrder[kChapterCount] = {0, 1, 2, 3, 4, 5, 6, kDrains, 7, 8, 9, kMire, kIcyPeaks, kCaldera, 10, 11, kFinale};
int chapterAt(int position);     // 0-based place in the story -> chapter
int positionOf(int chapter);     // and back (kChapterCount for a chapter that isn't in it)

std::vector<Unit> startingRoster();  // the player's army at the start of the campaign
Level makeLevel(int chapter);
void openArmory(std::vector<Unit>& army);      // trades the army's old weapons for silver (from the Vaults on)
constexpr int kArmoryChapter = 8;
constexpr int kRedWorld = 11;

// Chapter select: everyone who could have joined before a chapter, and levels to match it.
std::vector<Unit> companionsBefore(int chapter);
void catchUp(std::vector<Unit>& army, int chapter);  // raises anyone below the chapter's level; never lowers
