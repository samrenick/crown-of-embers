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
const Weapon kTwinDaggers{"Twin Daggers", WT::Sword, 6,  95, 20, 2,  1, 1};
const Weapon kSilverLance{"Silver Lance", WT::Lance, 13, 75, 0,  10, 1, 1};
const Weapon kKillerAxe  {"Killer Axe",   WT::Axe,   10, 65, 30, 11, 1, 1};
const Weapon kLongbow    {"Longbow",      WT::Bow,   5,  70, 0,  9,  2, 3, bit(MT::Flier)};
const Weapon kFlux       {"Flux",         WT::Tome,  7,  80, 0,  8,  1, 2};
const Weapon kHeal       {"Heal",         WT::Staff, 0,  0,  0,  2,  1, 1};
const Weapon kWoDao      {"Wo Dao",       WT::Sword, 6,  85, 25, 4,  1, 1};
const Weapon kSpear      {"Spear",        WT::Lance, 7,  75, 5,  9,  1, 2};
const Weapon kThunder    {"Thunder",      WT::Tome,  8,  80, 10, 6,  1, 2};
const Weapon kSilverSword{"Silver Sword", WT::Sword, 12, 80, 0,  8,  1, 1};
const Weapon kKillingEdge{"Killing Edge", WT::Sword, 9,  75, 30, 7,  1, 1};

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
    u.push_back(make("Sable", "Thief", P, MT::Infantry, 2, 6, {20, 6, 0, 11, 13, 7, 4, 2},
                     {75, 45, 5, 60, 70, 55, 25, 25}, kTwinDaggers, 0, 0));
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
    u.push_back(make("Rin", "Swordmaster", E, MT::Infantry, 3, 6, {21, 6, 0, 11, 13, 5, 4, 1},
                     {70, 40, 5, 60, 65, 40, 20, 20}, kWoDao, 6, 4, AIMode::InRange));
    u.back().recruitTalk = {
        {"Rowan", "You don't move like a brigand. What are you doing in Vargus's pay?"},
        {"Rin", "Eating. A blade from the far coast finds little work here."},
        {"Rowan", "Then work for us. The March needs that blade more than Vargus does."},
        {"Rin", "...Very well. Show me who to cut."},
    };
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
    u.push_back(make("Sellsword", "Sellsword", E, MT::Infantry, 3, 5, {23, 8, 0, 7, 7, 2, 5, 1},
                     none, kIronSword, 1, 1));
    u.push_back(make("Sellsword", "Sellsword", E, MT::Infantry, 3, 5, {23, 8, 0, 7, 7, 2, 5, 1},
                     none, kIronSword, 14, 6));
    lv.villages = {{15, 10, "Speedwing", 4, 2, "You came! Here, a feather from the old shrine. They say it quickens the step."}};
    lv.joiners.push_back(make("Lyra", "Troubadour", Team::Player, MT::Cavalry, 3, 7, {19, 1, 6, 6, 9, 8, 3, 8},
                              {55, 10, 45, 40, 55, 60, 15, 50}, kHeal, 0, 0));
    lv.intro = {
        {"", "Vargus's gold leads to Ashgate, a city emptied by fire. Its new master, Corvin, sells his blades to anyone."},
        {"Rowan", "Corvin answers to someone. Let's find out who."},
        {"Lyra", "Lord Rowan! I rode from the abbey when I heard. Nia can't patch the whole army alone. Let me help."},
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
    u.push_back(make("Wren", "Huntress", E, MT::Infantry, 5, 6, {23, 8, 0, 8, 10, 5, 5, 3},
                     {75, 45, 5, 50, 55, 40, 25, 25}, kSpear, 1, 4, AIMode::InRange));
    u.back().recruitTalk = {
        {"Rowan", "You're no clanswoman. Why hunt for Skarde?"},
        {"Wren", "He holds my village's hunting grounds. Fight him and we starve."},
        {"Rowan", "Then help us end him, and the mountain is yours again."},
        {"Wren", "...Fair trade. My spear's yours, lord."},
    };
    lv.villages = {
        {0, 8, "Seraph Robe", 0, 5, "The clans took everything but this robe. Wear it, and stand a little longer."},
        {14, 10, "Smith's Forge", -1, 2, "Skarde's men want my forge. I'd sooner it served you. Give that here."},
    };
    lv.joiners.push_back(make("Quill", "Ranger", Team::Player, MT::Infantry, 5, 5, {22, 8, 0, 10, 9, 6, 4, 3},
                              {70, 45, 5, 55, 50, 40, 20, 20}, kLongbow, 0, 0));
    lv.intro = {
        {"", "Corvin's coin bore the seal of an ember crown: the mark of Malrec, who calls himself king. His road runs over Ember Peak."},
        {"Pell", "Only wings can cross the summit. Their pegasi will try the same."},
        {"Quill", "Then you'll want someone who can shoot them down from the ridge. Name's Quill. I know these trails."},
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
    u.push_back(make("Myrmidon", "Myrmidon", E, MT::Infantry, 6, 5, {24, 8, 0, 11, 12, 3, 4, 1},
                     none, kSteelSword, 11, 3, AIMode::InRange));
    u.push_back(make("Bram", "Warrior", E, MT::Infantry, 7, 5, {32, 11, 0, 7, 8, 3, 6, 1},
                     {90, 55, 0, 40, 40, 30, 25, 10}, kSteelAxe, 2, 6, AIMode::InRange));
    u.back().recruitTalk = {
        {"Rowan", "You're a woodcutter, not a soldier. Who put that axe in your hands?"},
        {"Bram", "Ysolde's men. Said they'd burn the mill with my wife inside if I didn't."},
        {"Rowan", "Then let's go take that mill back from them."},
        {"Bram", "...Aye. I'll chop through anyone in the way."},
    };
    lv.villages = {
        {0, 3, "Dracoshield", 6, 2, "A scale from the river wyrm, my grandmother said. It turns aside blades."},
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

// Millbrook, the March's granary town, with a crossroads fort at its heart. Malrec's men pour in from
// the north and east to burn it while the townsfolk flee south. Hold out for eight turns, or break
// through to Brannoc at the north gate and end it early.
Level burningGranary() {
    Level lv;
    lv.name = "Chapter 5: The Burning Granary";
    lv.map = Map::fromStrings({
        "ff....F.=....fff",
        "f..##...=...##.f",
        "...#V...=...V#..",
        "..f.....=..f....",
        "....##..=..##...",
        "========F=======",
        "....##..=..##...",
        "..f.....=.....f.",
        "...#V...=...#...",
        "ff.##..F=F..##ff",
        "f.......=......f",
    });
    lv.objective = "Survive 8 turns";
    lv.surviveTurns = 8;
    lv.starts = {{8, 5}, {7, 5}, {9, 5}, {8, 6}, {7, 6}, {9, 6}, {8, 4}, {7, 4}};

    const Team E = Team::Enemy;
    const Stats none{};
    auto& u = lv.units;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    u.push_back(make("Brannoc", "General", E, MT::Armored, 13, 4, {38, 13, 0, 8, 4, 3, 15, 4},
                     none, kSilverLance, 6, 0, AIMode::Hold));
    u.back().isBoss = true;
    u.push_back(make("Warden", "Warden", E, MT::Armored, 7, 4, {29, 10, 0, 6, 3, 1, 13, 2},
                     none, kSteelLance, 7, 1, AIMode::Hold));
    u.push_back(make("Sniper", "Sniper", E, MT::Infantry, 7, 5, {23, 8, 0, 10, 8, 2, 4, 2},
                     none, kLongbow, 5, 0, AIMode::InRange));
    u.push_back(make("Berserker", "Berserker", E, MT::Infantry, 7, 5, {30, 11, 0, 6, 8, 0, 5, 0},
                     none, kKillerAxe, 8, 2));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 6, 5, {24, 8, 0, 6, 6, 1, 7, 1},
                     none, kIronLance, 10, 3, AIMode::InRange));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 6, 5, {24, 8, 0, 6, 6, 1, 7, 1},
                     none, kIronLance, 14, 4, AIMode::InRange));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 6, 5, {27, 10, 0, 5, 6, 0, 4, 0},
                     none, kIronAxe, 2, 1, AIMode::Raider));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 6, 5, {27, 10, 0, 5, 6, 0, 4, 0},
                     none, kIronAxe, 14, 1, AIMode::Raider));
    u.push_back(make("Mage", "Mage", E, MT::Infantry, 6, 5, {21, 0, 8, 7, 7, 1, 3, 7},
                     none, kFire, 11, 1, AIMode::InRange));
    u.push_back(make("Cavalier", "Cavalier", E, MT::Cavalry, 6, 7, {26, 9, 0, 7, 7, 1, 7, 1},
                     none, kIronLance, 15, 7));

    // Waves: north road, the east road, raiders from the west, then fliers.
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(2, make("Berserker", "Berserker", E, MT::Infantry, 7, 5, {30, 11, 0, 6, 8, 0, 5, 0},
                 none, kKillerAxe, 8, 0));
    wave(2, make("Soldier", "Soldier", E, MT::Infantry, 6, 5, {24, 8, 0, 6, 6, 1, 7, 1},
                 none, kIronLance, 12, 0));
    wave(3, make("Cavalier", "Cavalier", E, MT::Cavalry, 6, 7, {26, 9, 0, 7, 7, 1, 7, 1},
                 none, kIronLance, 15, 5));
    wave(3, make("Cavalier", "Cavalier", E, MT::Cavalry, 6, 7, {26, 9, 0, 7, 7, 1, 7, 1},
                 none, kJavelin, 15, 6));
    wave(4, make("Brigand", "Brigand", E, MT::Infantry, 6, 5, {27, 10, 0, 5, 6, 0, 4, 0},
                 none, kHandAxe, 0, 5, AIMode::Raider));
    wave(4, make("Thief", "Thief", E, MT::Infantry, 6, 6, {21, 6, 0, 10, 12, 3, 3, 1},
                 none, kIronSword, 0, 3, AIMode::Raider));
    wave(5, make("Pegasus Knight", "Pegasus Knight", E, MT::Flier, 6, 7, {22, 8, 0, 9, 12, 3, 5, 8},
                 none, kIronLance, 15, 0));
    wave(5, make("Pegasus Knight", "Pegasus Knight", E, MT::Flier, 6, 7, {22, 8, 0, 9, 12, 3, 5, 8},
                 none, kJavelin, 14, 0));
    wave(6, make("Berserker", "Berserker", E, MT::Infantry, 7, 5, {30, 11, 0, 6, 8, 0, 5, 0},
                 none, kKillerAxe, 8, 0));
    wave(6, make("Sniper", "Sniper", E, MT::Infantry, 7, 5, {23, 8, 0, 10, 8, 2, 4, 2},
                 none, kLongbow, 3, 0));
    wave(7, make("Cavalier", "Cavalier", E, MT::Cavalry, 7, 7, {27, 10, 0, 7, 8, 1, 7, 1},
                 none, kSteelLance, 15, 5));
    wave(7, make("Mercenary", "Mercenary", E, MT::Infantry, 7, 5, {26, 9, 0, 10, 10, 2, 5, 1},
                 none, kSteelSword, 0, 5));
    u.push_back(make("Pyromancer", "Pyromancer", E, MT::Infantry, 7, 5, {24, 0, 10, 7, 7, 1, 3, 7},
                     none, kElfire, 12, 3, AIMode::InRange));
    u.push_back(make("Pyromancer", "Pyromancer", E, MT::Infantry, 7, 5, {24, 0, 10, 7, 7, 1, 3, 7},
                     none, kElfire, 4, 3, AIMode::InRange));
    u.push_back(make("Ozric", "Sage", E, MT::Infantry, 8, 5, {25, 0, 10, 10, 9, 5, 4, 9},
                     {60, 5, 60, 50, 45, 40, 15, 50}, kThunder, 2, 9, AIMode::Hold));
    u.back().recruitTalk = {
        {"Rowan", "Old man, you're casting lightning, not fire. You're not one of Malrec's burners."},
        {"Ozric", "They took my students and promised to give them back if I behaved. I am behaving."},
        {"Rowan", "Malrec keeps no promises. Come with us and we'll find them."},
        {"Ozric", "...Bah. Fine. If I'm to be a traitor, I'll be a useful one."},
    };
    lv.villages = {
        {4, 2, "Goddess Icon", 5, 3, "My husband's icon. He'd want it to watch over someone brave. Go, quickly!"},
        {12, 2, "Talisman", 7, 3, "This charm kept the fever from our house. Perhaps it will keep Malrec's fire from yours."},
        {4, 8, "Smith's Forge", -1, 3, "The granary's gone, but my forge still burns. Give me a moment with that."},
    };
    lv.intro = {
        {"", "Word of the Drowned Ford reaches Malrec. His answer is fire: Brannoc marches on Millbrook, the granary of the March."},
        {"Mira", "Brannoc. He trained half the knights in the March. He'll burn every barn and call it strategy."},
        {"Rowan", "The townsfolk need time to get clear. We hold the crossroads until they're through the south gate."},
        {"Garrick", "Eight turns, my lord. Give me a fort and I'll give you eight turns."},
        {"Sable", "Or we cut the head off. Brannoc sits by the north gate. It's a short walk... for the brave."},
    };
    u[0].bossTalk = {
        {"Brannoc", "The bandit lord himself, come to save the wheat. The king will pay me in gold for your head."},
        {"Rowan", "You burned a town of farmers. There's no reward waiting for you."},
    };
    return lv;
}

// A drowned fen of reed islands and plank roads. Fliers rule here; everyone else wades through
// forest and follows the boardwalks to the witch Morwen's fort in the northeast.
Level hollowmere() {
    Level lv;
    lv.name = "Chapter 6: Hollowmere";
    lv.map = Map::fromStrings({
        "~~ff~~~~~~f..F..",
        "~fff~~~~~ff.....",
        "~f...~~~~f..ff~~",
        "~~.f.====...f~~~",
        "f.~~.~~~~~~=.~~~",
        "..~~f.F.f~~=.f~~",
        ".f.~~f..f~~====.",
        "...~~~.ff~~~~f..",
        "..f.=====~~.V...",
        ".F..f.~~~~~f..f.",
        "....~~~~~~~~f...",
    });
    lv.objective = "Defeat the boss";
    lv.starts = {{1, 9}, {2, 9}, {0, 10}, {1, 10}, {2, 10}, {3, 10}, {0, 8}, {1, 8}};

    const Team E = Team::Enemy;
    const Stats none{};
    auto& u = lv.units;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    u.push_back(make("Morwen", "Shaman", E, MT::Infantry, 14, 5, {34, 0, 14, 10, 9, 4, 6, 12},
                     none, kFlux, 13, 0, AIMode::Hold));
    u.back().isBoss = true;
    u.push_back(make("Warden", "Warden", E, MT::Armored, 8, 4, {30, 11, 0, 6, 3, 1, 13, 2},
                     none, kSteelLance, 12, 0, AIMode::Hold));
    u.push_back(make("Sniper", "Sniper", E, MT::Infantry, 8, 5, {24, 9, 0, 11, 9, 2, 4, 2},
                     none, kLongbow, 12, 1, AIMode::InRange));
    u.push_back(make("Shaman", "Shaman", E, MT::Infantry, 7, 5, {22, 0, 9, 8, 7, 1, 3, 8},
                     none, kFlux, 10, 2, AIMode::InRange));
    u.push_back(make("Shaman", "Shaman", E, MT::Infantry, 7, 5, {22, 0, 9, 8, 7, 1, 3, 8},
                     none, kFlux, 9, 3, AIMode::InRange));
    u.push_back(make("Orin", "Shaman", E, MT::Infantry, 6, 5, {21, 0, 8, 7, 8, 5, 3, 8},
                     {60, 5, 55, 45, 45, 40, 15, 45}, kFlux, 6, 5, AIMode::InRange));
    u.back().recruitTalk = {
        {"Orin", "Stay back! Morwen will feel it if I let you pass. She feels everything in this fen."},
        {"Rowan", "She's Malrec's witch, not yours. You don't have to serve either of them."},
        {"Orin", "...She took me in when the March forgot me. But she's never once asked what I wanted."},
        {"Orin", "Fine. I'll show you the dry paths. Don't make me regret it."},
    };
    u.push_back(make("Dark Flier", "Dark Flier", E, MT::Flier, 7, 7, {23, 8, 0, 9, 12, 3, 5, 8},
                     none, kIronLance, 8, 4));
    u.push_back(make("Dark Flier", "Dark Flier", E, MT::Flier, 7, 7, {23, 8, 0, 9, 12, 3, 5, 8},
                     none, kJavelin, 4, 7));
    u.push_back(make("Berserker", "Berserker", E, MT::Infantry, 7, 5, {31, 11, 0, 6, 8, 0, 5, 0},
                     none, kKillerAxe, 8, 6, AIMode::InRange));
    u.push_back(make("Mercenary", "Mercenary", E, MT::Infantry, 7, 5, {26, 9, 0, 10, 10, 2, 5, 1},
                     none, kSteelSword, 11, 5, AIMode::InRange));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 7, 5, {28, 10, 0, 5, 7, 0, 5, 0},
                     none, kSteelAxe, 2, 2));
    u.push_back(make("Thief", "Thief", E, MT::Infantry, 6, 6, {21, 6, 0, 10, 12, 3, 3, 1},
                     none, kIronSword, 15, 10, AIMode::Raider));

    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(3, make("Dark Flier", "Dark Flier", E, MT::Flier, 7, 7, {23, 8, 0, 9, 12, 3, 5, 8},
                 none, kIronLance, 15, 10));
    wave(5, make("Dark Flier", "Dark Flier", E, MT::Flier, 7, 7, {23, 8, 0, 9, 12, 3, 5, 8},
                 none, kJavelin, 0, 0));
    wave(5, make("Shaman", "Shaman", E, MT::Infantry, 7, 5, {22, 0, 9, 8, 7, 1, 3, 8},
                 none, kFlux, 15, 0, AIMode::InRange));
    u.push_back(make("Necromancer", "Necromancer", E, MT::Infantry, 10, 5, {28, 0, 12, 9, 8, 2, 4, 10},
                     none, kFlux, 14, 0, AIMode::InRange));
    u.push_back(make("Ronin", "Ronin", E, MT::Infantry, 10, 5, {29, 11, 0, 13, 13, 4, 6, 2},
                     none, kKillingEdge, 13, 2, AIMode::InRange));
    lv.villages = {
        {12, 8, "Spirit Dust", 2, 2, "The witch's lights never come this far. Take this dust; it glows when magic is near."},
    };
    lv.joiners.push_back(make("Ash", "Falcon Knight", Team::Player, MT::Flier, 10, 8, {27, 9, 3, 12, 15, 8, 6, 10},
                              {70, 45, 20, 50, 60, 45, 20, 45}, kSteelLance, 0, 0));
    lv.intro = {
        {"", "The castle road runs through Hollowmere, a drowned fen where Morwen, Malrec's witch, raises lights to drown travelers."},
        {"Ash", "Pell! I got your letter. The Falcon Wing sends one rider, and it's me. Where do you want me?"},
        {"Pell", "The water's no trouble from the sky. The rest of you, stick to the boardwalks and the reeds."},
        {"Elsa", "That's dark magic in the air. Flux. It cuts through armor like it isn't there. Keep Garrick back."},
        {"Nia", "There's a boy among the shamans by the old fort. He looks more frightened than we are."},
        {"Rowan", "Then I'll talk to him before anyone draws steel."},
    };
    u[0].bossTalk = {
        {"Morwen", "Every soul that drowns here feeds the ember crown, little lord. Yours will burn very bright."},
    };
    return lv;
}

// The castle's outer wall. A moat with three bridges, three gates held by wardens, and snipers
// on the towers behind them. Malrec's garrison captain Dorne means to bleed you on the stones.
Level outerWalls() {
    Level lv;
    lv.name = "Chapter 7: The Outer Walls";
    lv.map = Map::fromStrings({
        "#..F....F....F.#",
        "#..............#",
        "#.F..r....r..F.#",
        "###.####.####.##",
        "..r.....=.....r.",
        "......f.=.f.....",
        ".f..r...=...r.f.",
        "~~~=~~~~=~~~~=~~",
        "...=....=....=..",
        ".f..f..F=F..f.f.",
        "........=.......",
    });
    lv.objective = "Rout the enemy";
    lv.rout = true;
    lv.starts = {{8, 10}, {7, 10}, {9, 10}, {7, 9}, {9, 9}, {6, 10}, {10, 10}, {8, 9}};

    const Team E = Team::Enemy;
    const Stats none{};
    auto& u = lv.units;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    u.push_back(make("Dorne", "General", E, MT::Armored, 12, 4, {36, 12, 0, 8, 4, 3, 14, 4},
                     none, kSilverLance, 8, 3, AIMode::Hold));
    u.back().bossTalk = {
        {"Dorne", "Thirty years I've held this gate. A boy with a needle won't be what breaks it."},
        {"Rowan", "It isn't the needle, Dorne. It's everyone standing behind me."},
    };
    u.push_back(make("Warden", "Warden", E, MT::Armored, 8, 4, {30, 11, 0, 6, 3, 1, 13, 2},
                     none, kSteelLance, 3, 3, AIMode::Hold));
    u.push_back(make("Warden", "Warden", E, MT::Armored, 8, 4, {30, 11, 0, 6, 3, 1, 13, 2},
                     none, kSteelLance, 13, 3, AIMode::Hold));
    u.push_back(make("Sniper", "Sniper", E, MT::Infantry, 8, 5, {24, 9, 0, 11, 9, 2, 4, 2},
                     none, kLongbow, 2, 2, AIMode::Hold));
    u.push_back(make("Sniper", "Sniper", E, MT::Infantry, 8, 5, {24, 9, 0, 11, 9, 2, 4, 2},
                     none, kLongbow, 13, 2, AIMode::Hold));
    u.push_back(make("Shaman", "Shaman", E, MT::Infantry, 7, 5, {22, 0, 9, 8, 7, 1, 3, 8},
                     none, kFlux, 6, 1, AIMode::InRange));
    u.push_back(make("Mage", "Mage", E, MT::Infantry, 7, 5, {22, 0, 9, 8, 8, 1, 3, 8},
                     none, kElfire, 10, 1, AIMode::InRange));
    u.push_back(make("Berserker", "Berserker", E, MT::Infantry, 8, 5, {32, 12, 0, 7, 9, 0, 5, 0},
                     none, kKillerAxe, 4, 6));
    u.push_back(make("Berserker", "Berserker", E, MT::Infantry, 8, 5, {32, 12, 0, 7, 9, 0, 5, 0},
                     none, kKillerAxe, 12, 6));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 7, 5, {25, 9, 0, 7, 6, 1, 8, 1},
                     none, kSteelLance, 6, 5, AIMode::InRange));
    u.push_back(make("Soldier", "Soldier", E, MT::Infantry, 7, 5, {25, 9, 0, 7, 6, 1, 8, 1},
                     none, kSteelLance, 10, 5, AIMode::InRange));
    u.push_back(make("Cavalier", "Cavalier", E, MT::Cavalry, 7, 7, {27, 10, 0, 7, 8, 1, 7, 1},
                     none, kJavelin, 1, 4));
    u.push_back(make("Cavalier", "Cavalier", E, MT::Cavalry, 7, 7, {27, 10, 0, 7, 8, 1, 7, 1},
                     none, kJavelin, 14, 4));

    // The garrison sallies out through the gates, then the castle's fliers join in.
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(3, make("Berserker", "Berserker", E, MT::Infantry, 8, 5, {32, 12, 0, 7, 9, 0, 5, 0},
                 none, kKillerAxe, 3, 1));
    wave(3, make("Mercenary", "Mercenary", E, MT::Infantry, 8, 5, {27, 10, 0, 11, 10, 2, 6, 1},
                 none, kSteelSword, 13, 1));
    wave(5, make("Dark Flier", "Dark Flier", E, MT::Flier, 8, 7, {24, 9, 0, 10, 13, 3, 6, 8},
                 none, kJavelin, 1, 0));
    wave(5, make("Dark Flier", "Dark Flier", E, MT::Flier, 8, 7, {24, 9, 0, 10, 13, 3, 6, 8},
                 none, kIronLance, 14, 0));
    u.push_back(make("Dain", "Hero", E, MT::Infantry, 12, 5, {34, 13, 0, 14, 13, 6, 10, 4},
                     {85, 50, 5, 50, 45, 35, 35, 20}, kSilverSword, 7, 4, AIMode::Hold));
    u.back().recruitTalk = {
        {"Rowan", "Dain? The champion of the March tourneys, fighting for Malrec?"},
        {"Dain", "My lord's family sits in his dungeon. Every gate I hold buys them a day."},
        {"Rowan", "Then hold nothing. We'll open those dungeons ourselves."},
        {"Dain", "...If you're lying, boy, I'll kill you myself. Lead on."},
    };
    u.push_back(make("Myrmidon", "Myrmidon", E, MT::Infantry, 12, 5, {30, 11, 0, 15, 16, 4, 7, 3},
                     none, kKillingEdge, 2, 5));
    lv.intro = {
        {"", "Past the fen, Malrec's castle rises behind a moat and a ring of towers. Captain Dorne has never lost the wall."},
        {"Tobin", "Snipers on both towers. Longbows: they'll reach us from three tiles off. Pell, keep clear of them."},
        {"Garrick", "Wardens in every gate. Heavy plate. Rowan's rapier or Elsa's fire, or we're here all week."},
        {"Rowan", "Nobody gets behind us this time. We clear the whole wall, every last soldier, then we take the castle."},
    };
    return lv;
}

// The usurper's castle. A courtyard leads through three gates into a pillared hall, and a single
// door opens onto the throne room, where the sorcerer-king Malrec waits behind two generals.
Level emberThrone() {
    Level lv;
    lv.name = "Chapter 8: The Ember Throne";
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
    u.push_back(make("Necromancer", "Necromancer", E, MT::Infantry, 14, 5, {32, 0, 14, 11, 9, 3, 6, 12},
                     none, kFlux, 13, 1, AIMode::InRange));
    u.push_back(make("Ronin", "Ronin", E, MT::Infantry, 14, 5, {33, 13, 0, 15, 15, 5, 8, 3},
                     none, kKillingEdge, 3, 1, AIMode::InRange));
    lv.intro = {
        {"", "The outer walls are breached. Malrec's castle stands open above the ruins of the March, and the last of his guard waits inside."},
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
        case 4: return burningGranary();
        case 5: return hollowmere();
        case 6: return outerWalls();
        case 7: return emberThrone();
        default: return borderFields();
    }
}
