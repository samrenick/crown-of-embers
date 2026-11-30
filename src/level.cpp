#include "level.h"

namespace {

using WT = WeaponType;
using MT = MoveType;

const Weapon kRapier     {"Rapier",       WT::Sword, 7,  95, 10, 5,  1, 1, bit(MT::Armored) | bit(MT::Cavalry)};
const Weapon kIronSword  {"Iron Sword",   WT::Sword, 5,  90, 0,  5,  1, 1};
const Weapon kSteelSword {"Steel Sword",  WT::Sword, 8,  75, 0,  10, 1, 1};
const Weapon kIronLance  {"Iron Lance",   WT::Lance, 7,  80, 0,  8,  1, 1};
const Weapon kSteelLance {"Steel Lance",  WT::Lance, 10, 70, 0,  13, 1, 1};
const Weapon kJavelin    {"Javelin",      WT::Lance, 6,  65, 0,  11, 1, 2};
const Weapon kIronAxe    {"Iron Axe",     WT::Axe,   8,  75, 0,  10, 1, 1};
const Weapon kSteelAxe   {"Steel Axe",    WT::Axe,   11, 65, 0,  15, 1, 1};
const Weapon kHandAxe    {"Hand Axe",     WT::Axe,   7,  60, 0,  12, 1, 2};
const Weapon kIronBow    {"Iron Bow",     WT::Bow,   6,  85, 0,  5,  2, 2, bit(MT::Flier)};
const Weapon kFire       {"Fire",         WT::Tome,  5,  90, 0,  4,  1, 2};
const Weapon kElfire     {"Elfire",       WT::Tome,  8,  85, 0,  6,  1, 2};
const Weapon kTwinDaggers{"Twin Daggers", WT::Sword, 4,  95, 15, 2,  1, 1};
const Weapon kHeal       {"Heal",         WT::Staff, 0,  0,  0,  2,  1, 1};

Unit make(const char* name, const char* cls, Team team, MT mt, int level, int mov,
          Stats stats, Stats growths, const Weapon& w, int x, int y, AIMode ai = AIMode::Charge) {
    Unit u;
    u.name = name;
    u.className = cls;
    u.team = team;
    u.moveType = mt;
    u.level = level;
    u.mov = mov;
    u.stats = stats;
    u.growths = growths;
    u.hp = stats.hp;
    u.weapon = w;
    u.x = x;
    u.y = y;
    u.ai = ai;
    return u;
}

}  // namespace

std::vector<Unit> startingRoster() {
    const Team P = Team::Player;
    std::vector<Unit> u;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    u.push_back(make("Rowan", "Lord", P, MT::Infantry, 1, 5, {20, 6, 0, 7, 8, 6, 5, 1},
                     {80, 45, 10, 50, 55, 45, 30, 25}, kRapier, 0, 0));
    u.back().isLord = true;
    u.push_back(make("Mira", "Cavalier", P, MT::Cavalry, 2, 7, {22, 7, 0, 6, 7, 4, 7, 1},
                     {85, 45, 5, 40, 40, 30, 25, 15}, kIronLance, 0, 0));
    u.push_back(make("Garrick", "Knight", P, MT::Armored, 3, 4, {26, 9, 0, 5, 2, 2, 12, 1},
                     {90, 50, 0, 30, 15, 25, 50, 15}, kIronLance, 0, 0));
    u.push_back(make("Tobin", "Archer", P, MT::Infantry, 2, 5, {18, 6, 0, 8, 7, 4, 3, 2},
                     {70, 40, 5, 55, 45, 35, 15, 15}, kIronBow, 0, 0));
    u.push_back(make("Elsa", "Mage", P, MT::Infantry, 2, 5, {16, 0, 7, 6, 7, 5, 2, 6},
                     {55, 5, 55, 40, 50, 35, 10, 40}, kFire, 0, 0));
    u.push_back(make("Pell", "Pegasus Knight", P, MT::Flier, 2, 7, {21, 7, 0, 9, 12, 7, 5, 7},
                     {70, 45, 10, 50, 65, 50, 20, 40}, kIronLance, 0, 0));
    u.push_back(make("Nia", "Cleric", P, MT::Infantry, 1, 5, {15, 0, 5, 4, 6, 8, 1, 7},
                     {50, 5, 50, 30, 45, 60, 10, 50}, kHeal, 0, 0));
    u.push_back(make("Sable", "Thief", P, MT::Infantry, 2, 6, {17, 5, 0, 10, 12, 6, 3, 2},
                     {65, 35, 5, 55, 65, 50, 15, 25}, kTwinDaggers, 0, 0));
    return u;
}

namespace {

Level borderFields() {
    Level lv;
    lv.name = "Chapter 1: The Border Fields";
    lv.map = Map::fromStrings({
        "mm....ff...#####",
        "m...f......#.T.#",
        "...fff..~~.#...#",
        "..F.f...~~.##.##",
        "........~~......",
        ".Vff....~~..ff..",
        "......f.......F.",
        "..mm...ff..~~...",
        "...m.......~~.f.",
        ".....F..ff......",
        ".........V....mm",
    });
    lv.objective = "Defeat the boss";
    lv.starts = {{2, 9}, {1, 8}, {3, 10}, {1, 10}, {4, 9}, {0, 9}, {2, 10}, {0, 10}};

    const Team E = Team::Enemy;
    const Stats none{};
    auto& u = lv.units;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    u.push_back(make("Vargus", "General", E, MT::Armored, 8, 4, {24, 9, 0, 6, 3, 3, 8, 3},
                     none, kJavelin, 13, 1, AIMode::Hold));
    u.back().isBoss = true;
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 2, 5, {20, 6, 0, 4, 4, 1, 5, 1},
                     none, kIronLance, 13, 3, AIMode::InRange));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 2, 5, {18, 5, 0, 5, 5, 1, 3, 1},
                     none, kIronBow, 12, 2, AIMode::InRange));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 2, 5, {22, 7, 0, 3, 5, 0, 3, 0},
                     none, kIronAxe, 5, 2, AIMode::Raider));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 2, 5, {22, 7, 0, 3, 5, 0, 3, 0},
                     none, kIronAxe, 4, 1));
    u.push_back(make("Mercenary", "Mercenary", E, MT::Infantry, 3, 5, {22, 7, 0, 8, 8, 2, 4, 1},
                     none, kSteelSword, 10, 5));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 2, 5, {20, 6, 0, 4, 4, 1, 5, 1},
                     none, kIronLance, 14, 6, AIMode::InRange));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 2, 5, {18, 5, 0, 5, 5, 1, 3, 1},
                     none, kIronBow, 10, 4));
    u.push_back(make("Mage", "Mage", E, MT::Infantry, 3, 5, {18, 0, 6, 5, 5, 1, 2, 5},
                     none, kFire, 12, 5, AIMode::InRange));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 2, 5, {22, 7, 0, 3, 5, 0, 3, 0},
                     none, kIronAxe, 14, 8, AIMode::Raider));
    lv.villages = {
        {1, 5, "Energy Ring", 1, 2, "Thank the stars! Take this ring, it was my son's. May it lend you strength."},
        {9, 10, "Smith's Forge", -1, 2, "Raiders took my boy's sword, but not my hammer. Let me hone that blade."},
    };
    lv.intro = {
        {"", "The border keep has fallen. Lord Vargus and his hired brigands now raid the villages of the Ember March."},
        {"Rowan", "We take back the keep today. Garrick, hold the line. Mira, ride with me."},
        {"Mira", "Brigands are already heading for the farms. If they reach a village, it burns."},
        {"Rowan", "Then we get there first. Visit any village we can reach, and the people will help us."},
    };
    u[0].bossTalk = {{"Vargus", "A boy with a needle? Come, then. This throne is mine now."}};
    return lv;
}

// An abandoned city split by a canal. Streets are open ground, rubble slows everyone but fliers,
// and the boss holds the throne of a ruined cathedral at the north end.
Level ashenCity() {
    Level lv;
    lv.name = "Chapter 2: The Ashen City";
    lv.map = Map::fromStrings({
        "#r==###T###==r.#",
        "#.=.#.....#.=..#",
        "..=.##r..##.=r..",
        "==============r=",
        "~~=~~~=~~~~~=~~~",
        "r.=.##.=.#F.=.r.",
        "..=.##r=..#.=...",
        "===========r====",
        ".#.r##.=..##.=#.",
        ".F..#..=.r..r=..",
        "....r..=....#..V",
    });
    lv.objective = "Defeat the boss";
    lv.starts = {{2, 9}, {0, 10}, {3, 10}, {1, 10}, {0, 9}, {2, 10}, {3, 9}, {0, 8}};

    const Team E = Team::Enemy;
    const Stats none{};
    auto& u = lv.units;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    u.push_back(make("Corvin", "Mercenary", E, MT::Infantry, 10, 5, {28, 9, 0, 9, 8, 4, 4, 1},
                     none, kSteelSword, 7, 0, AIMode::Hold));
    u.back().isBoss = true;
    u.push_back(make("Knight", "Knight", E, MT::Armored, 4, 4, {25, 8, 0, 4, 2, 1, 10, 0},
                     none, kIronLance, 8, 2, AIMode::Hold));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 3, 5, {19, 6, 0, 6, 5, 1, 3, 1},
                     none, kIronBow, 5, 1, AIMode::InRange));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 3, 5, {19, 6, 0, 6, 5, 1, 3, 1},
                     none, kIronBow, 9, 1, AIMode::InRange));
    u.push_back(make("Mage", "Mage", E, MT::Infantry, 3, 5, {18, 0, 6, 5, 5, 1, 2, 5},
                     none, kFire, 13, 2, AIMode::InRange));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 3, 5, {21, 7, 0, 5, 4, 1, 6, 1},
                     none, kIronLance, 6, 4, AIMode::InRange));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 3, 5, {21, 7, 0, 5, 4, 1, 6, 1},
                     none, kIronLance, 12, 4, AIMode::InRange));
    u.push_back(make("Hale", "Mercenary", E, MT::Infantry, 4, 5, {24, 8, 0, 9, 9, 3, 5, 1},
                     {80, 45, 0, 50, 50, 30, 25, 15}, kSteelSword, 10, 5, AIMode::InRange));
    u.back().recruitTalk = {
        {"Rowan", "You fight like a soldier, not a cutthroat. Why serve Corvin?"},
        {"Hale", "He pays. Or he did, before the city burned. You'd have a sellsword?"},
        {"Rowan", "I'd have a friend. Fight for the March."},
        {"Hale", "Ha! Fine. Point me at Corvin."},
    };
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 3, 5, {23, 8, 0, 3, 5, 0, 3, 0},
                     none, kIronAxe, 6, 6));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 3, 5, {23, 8, 0, 3, 5, 0, 3, 0},
                     none, kIronAxe, 14, 5, AIMode::Raider));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 2, 5, {22, 7, 0, 3, 5, 0, 3, 0},
                     none, kIronAxe, 9, 9));
    lv.villages = {{15, 10, "Speedwing", 4, 2, "You came! Here, a feather from the old shrine. They say it quickens the step."}};
    lv.intro = {
        {"", "Vargus's gold leads to Ashgate, a city emptied by fire. Its new master, Corvin, sells his blades to anyone."},
        {"Rowan", "Corvin answers to someone. Let's find out who."},
        {"Sable", "His men aren't all loyal, my lord. That one in the east with the steel sword was a soldier once. Try talking to him."},
    };
    u[0].bossTalk = {{"Corvin", "Vargus was a fool. I'm not. The man in the castle pays double for your head."}};
    return lv;
}

// A mountain whose summit only fliers can cross. Roads wind around both flanks to a hill keep on
// the far side; armored and mounted units must take the long way, while infantry can scramble over
// the shoulders. Enemy pegasus knights strike straight across the peaks.
Level emberPeak() {
    Level lv;
    lv.name = "Chapter 3: Ember Peak";
    lv.map = Map::fromStrings({
        "mm.f.#..T..#.fmm",
        "m.===.......===m",
        "..=f.##F.F##f.=.",
        ".f=.mm^^^^^^m.=f",
        "..=mm^^^^^^^m.=.",
        "f.=m^^^^^^^^mm=.",
        "..=.m^^^^^^mm.=.",
        ".f=..mmm^mmm.f=.",
        "V.==..f.m.f..==.",
        "...===========..",
        "F.f...........VF",
    });
    lv.objective = "Defeat the boss";
    lv.starts = {{8, 10}, {9, 10}, {6, 9}, {7, 9}, {8, 9}, {9, 9}, {7, 10}, {6, 10}};

    const Team E = Team::Enemy;
    const Stats none{};
    auto& u = lv.units;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    u.push_back(make("Skarde", "Brigand", E, MT::Infantry, 12, 5, {34, 11, 0, 8, 9, 3, 6, 1},
                     none, kHandAxe, 8, 0, AIMode::Hold));
    u.back().isBoss = true;
    u.push_back(make("Knight", "Knight", E, MT::Armored, 5, 4, {26, 9, 0, 5, 2, 1, 11, 1},
                     none, kIronLance, 5, 1, AIMode::Hold));
    u.push_back(make("Knight", "Knight", E, MT::Armored, 5, 4, {26, 9, 0, 5, 2, 1, 11, 1},
                     none, kIronLance, 11, 1, AIMode::Hold));
    u.push_back(make("Mage", "Mage", E, MT::Infantry, 4, 5, {19, 0, 7, 6, 6, 1, 2, 6},
                     none, kFire, 8, 1, AIMode::InRange));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 4, 5, {22, 7, 0, 5, 5, 1, 6, 1},
                     none, kIronLance, 7, 2, AIMode::InRange));
    u.push_back(make("Mercenary", "Mercenary", E, MT::Infantry, 5, 5, {24, 8, 0, 9, 9, 2, 5, 1},
                     none, kSteelSword, 13, 2));
    u.push_back(make("Pegasus Knight", "Pegasus Knight", E, MT::Flier, 4, 7, {19, 6, 0, 7, 10, 3, 4, 6},
                     none, kIronLance, 7, 4, AIMode::InRange));
    u.push_back(make("Pegasus Knight", "Pegasus Knight", E, MT::Flier, 4, 7, {19, 6, 0, 7, 10, 3, 4, 6},
                     none, kIronLance, 10, 5, AIMode::InRange));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 4, 5, {20, 6, 0, 7, 6, 1, 3, 1},
                     none, kIronBow, 4, 4, AIMode::InRange));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 4, 5, {20, 6, 0, 7, 6, 1, 3, 1},
                     none, kIronBow, 12, 4, AIMode::InRange));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 4, 5, {25, 8, 0, 4, 6, 0, 3, 0},
                     none, kIronAxe, 3, 5, AIMode::Raider));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 4, 5, {25, 8, 0, 4, 6, 0, 3, 0},
                     none, kIronAxe, 13, 5, AIMode::Raider));
    lv.villages = {
        {0, 8, "Seraph Robe", 0, 5, "The clans took everything but this robe. Wear it, and stand a little longer."},
        {14, 10, "Smith's Forge", -1, 2, "Skarde's men want my forge. I'd sooner it served you. Give that here."},
    };
    lv.intro = {
        {"", "Corvin's coin bore the seal of an ember crown: the mark of Malrec, who calls himself king. His road runs over Ember Peak."},
        {"Pell", "Only wings can cross the summit. Their pegasi will try the same."},
        {"Rowan", "Then the rest of us take the roads. The clans will go for the mountain villages first. Don't let them."},
    };
    u[0].bossTalk = {{"Skarde", "The king promised me this whole mountain. You'll make a fine cairn, little lord."}};
    return lv;
}

// A river crossing. Two bridges and a wooded ford in the middle lead north to a palisaded camp
// where the knight-captain Ysolde waits. Enemy cavaliers ride out across the bridges to meet you.
Level drownedFord() {
    Level lv;
    lv.name = "Chapter 4: The Drowned Ford";
    lv.map = Map::fromStrings({
        "m..f.#.F.#..f.mm",
        "...f.#...#...fVm",
        "..ff.##.##..ff..",
        "V...............",
        "~~~=~~~ff~~~~=~~",
        "~~~=~~~ff~~~~=~~",
        "..f=......f..=..",
        ".......mm.......",
        "..f.........ff..",
        ".F....f.......F.",
        "................",
    });
    lv.objective = "Defeat the boss";
    lv.starts = {{7, 10}, {8, 10}, {7, 9}, {8, 9}, {9, 9}, {9, 10}, {6, 10}, {5, 10}};

    const Team E = Team::Enemy;
    const Stats none{};
    auto& u = lv.units;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    u.push_back(make("Ysolde", "Paladin", E, MT::Cavalry, 13, 7, {36, 12, 0, 10, 9, 5, 9, 3},
                     none, kSteelLance, 7, 0, AIMode::Hold));
    u.back().isBoss = true;
    u.push_back(make("Knight", "Knight", E, MT::Armored, 6, 4, {27, 9, 0, 5, 3, 1, 11, 1},
                     none, kIronLance, 7, 2, AIMode::Hold));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 5, 5, {21, 7, 0, 7, 6, 1, 4, 1},
                     none, kIronBow, 6, 1, AIMode::InRange));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 5, 5, {21, 7, 0, 7, 6, 1, 4, 1},
                     none, kIronBow, 8, 1, AIMode::InRange));
    u.push_back(make("Cavalier", "Cavalier", E, MT::Cavalry, 5, 7, {24, 8, 0, 6, 7, 1, 6, 1},
                     none, kIronLance, 1, 3));
    u.push_back(make("Kael", "Cavalier", E, MT::Cavalry, 5, 7, {25, 8, 0, 7, 8, 3, 7, 2},
                     {80, 45, 0, 45, 45, 35, 30, 15}, kIronLance, 14, 3));
    u.back().recruitTalk = {
        {"Kael", "Rowan? The old lord's son? They told us you were a bandit."},
        {"Rowan", "They told you wrong. Ysolde serves a usurper. Ride with us."},
        {"Kael", "Then my lance has been pointed the wrong way. No longer."},
    };
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 5, 5, {23, 8, 0, 6, 5, 1, 7, 1},
                     none, kIronLance, 3, 3, AIMode::InRange));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 5, 5, {23, 8, 0, 6, 5, 1, 7, 1},
                     none, kIronLance, 13, 3, AIMode::InRange));
    u.push_back(make("Mage", "Mage", E, MT::Infantry, 5, 5, {20, 0, 8, 6, 6, 1, 2, 6},
                     none, kFire, 10, 3, AIMode::InRange));
    u.push_back(make("Mercenary", "Mercenary", E, MT::Infantry, 5, 5, {24, 8, 0, 9, 9, 2, 5, 1},
                     none, kSteelSword, 7, 3, AIMode::InRange));
    u.push_back(make("Pegasus Knight", "Pegasus Knight", E, MT::Flier, 5, 7, {20, 7, 0, 8, 11, 3, 4, 7},
                     none, kIronLance, 8, 4));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 5, 5, {26, 9, 0, 4, 6, 0, 4, 0},
                     none, kIronAxe, 10, 7));
    u.push_back(make("Thief", "Thief", E, MT::Infantry, 4, 6, {19, 5, 0, 9, 11, 3, 3, 1},
                     none, kIronSword, 3, 7, AIMode::Raider));
    lv.villages = {
        {0, 10, "Dracoshield", 6, 2, "A scale from the river wyrm, my grandmother said. It turns aside blades."},
        {14, 1, "Smith's Forge", -1, 3, "A flier, landing in my yard! Here, let me sharpen that for the fight ahead."},
    };
    lv.intro = {
        {"", "Beyond the peak, the river Drown runs high. Ysolde, Malrec's knight-captain, holds the only crossing."},
        {"Rowan", "Her riders will come over the bridges. My rapier pierces horse armor, so I'll lead."},
        {"Mira", "One of her riders keeps glancing our way. Kael, I knew him at the academy. He might listen to you."},
    };
    u[0].bossTalk = {{"Ysolde", "I swore an oath to the crown, boy. Whoever wears it. Turn back, or drown."}};
    return lv;
}

// The usurper's castle. A courtyard leads through three gates into a pillared hall, and a single
// door opens onto the throne room, where the sorcerer-king Malrec waits behind two generals.
Level emberThrone() {
    Level lv;
    lv.name = "Chapter 5: The Ember Throne";
    lv.map = Map::fromStrings({
        "#..F#..T..#F...#",
        "#...#.....#....#",
        "#...##...##....#",
        "#.....#=#......#",
        "#.r....=....r..#",
        "#.....F=F......#",
        "##.##..=..##.###",
        "...#...=...#....",
        ".r.#...=...#.r..",
        ".......=........",
        "..f....=....f...",
    });
    lv.objective = "Defeat the boss";
    lv.starts = {{7, 10}, {8, 10}, {6, 10}, {7, 9}, {8, 9}, {6, 9}, {9, 10}, {5, 10}};

    const Team E = Team::Enemy;
    const Stats none{};
    auto& u = lv.units;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    u.push_back(make("Malrec", "Sorcerer", E, MT::Infantry, 16, 5, {38, 0, 13, 10, 9, 5, 6, 10},
                     none, kElfire, 7, 0, AIMode::Hold));
    u.back().isBoss = true;
    u.push_back(make("General", "General", E, MT::Armored, 8, 4, {30, 11, 0, 6, 3, 2, 13, 3},
                     none, kSteelLance, 6, 2, AIMode::Hold));
    u.push_back(make("General", "General", E, MT::Armored, 8, 4, {30, 11, 0, 6, 3, 2, 13, 3},
                     none, kSteelLance, 8, 2, AIMode::Hold));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 6, 5, {22, 7, 0, 8, 7, 1, 4, 2},
                     none, kIronBow, 2, 1, AIMode::InRange));
    u.push_back(make("Mage", "Mage", E, MT::Infantry, 6, 5, {21, 0, 8, 7, 7, 1, 3, 7},
                     none, kFire, 12, 1, AIMode::InRange));
    u.push_back(make("Knight", "Knight", E, MT::Armored, 7, 4, {28, 10, 0, 6, 3, 1, 12, 1},
                     none, kIronLance, 2, 6, AIMode::Hold));
    u.push_back(make("Knight", "Knight", E, MT::Armored, 7, 4, {28, 10, 0, 6, 3, 1, 12, 1},
                     none, kIronLance, 12, 6, AIMode::Hold));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 6, 5, {24, 8, 0, 6, 6, 1, 7, 1},
                     none, kIronLance, 6, 5, AIMode::Hold));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 6, 5, {24, 8, 0, 6, 6, 1, 7, 1},
                     none, kIronLance, 8, 5, AIMode::Hold));
    u.push_back(make("Mercenary", "Mercenary", E, MT::Infantry, 6, 5, {25, 9, 0, 10, 9, 2, 5, 1},
                     none, kSteelSword, 4, 4, AIMode::InRange));
    u.push_back(make("Mercenary", "Mercenary", E, MT::Infantry, 6, 5, {25, 9, 0, 10, 9, 2, 5, 1},
                     none, kSteelSword, 10, 4, AIMode::InRange));
    u.push_back(make("Dark Flier", "Dark Flier", E, MT::Flier, 6, 7, {21, 7, 0, 9, 12, 3, 5, 7},
                     none, kIronLance, 13, 2));
    u.push_back(make("Sera", "Dark Flier", E, MT::Flier, 6, 7, {22, 8, 0, 10, 13, 5, 5, 8},
                     {70, 45, 10, 50, 60, 45, 20, 40}, kIronLance, 2, 3));
    u.back().recruitTalk = {
        {"Sera", "Lord Rowan. Malrec holds my family in his dungeons. I fly for him or they hang."},
        {"Rowan", "Then help us end him, and they walk free tonight. You have my word."},
        {"Sera", "...My wings are yours."},
    };
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 6, 5, {27, 10, 0, 5, 6, 0, 4, 0},
                     none, kSteelAxe, 1, 8));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 6, 5, {27, 10, 0, 5, 6, 0, 4, 0},
                     none, kSteelAxe, 14, 8));
    lv.intro = {
        {"", "The Ember Throne. Malrec's castle stands above the ruins of the March, and the last of his guard waits inside."},
        {"Rowan", "Everyone who fell to get us here, this is for them. Forward!"},
    };
    u[0].bossTalk = {
        {"Malrec", "The March burned once for my crown. It will burn again. Come, little lord. Warm yourself."},
        {"Rowan", "This ends now, Malrec."},
    };
    return lv;
}

}  // namespace

Level makeLevel(int chapter) {
    switch (chapter) {
        case 1: return ashenCity();
        case 2: return emberPeak();
        case 3: return drownedFord();
        case 4: return emberThrone();
        default: return borderFields();
    }
}
