#include "level.h"
#include <algorithm>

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
// From Malrec's armory: what the army's old weapons are swapped for (see openArmory).
const Weapon kSilverAxe  {"Silver Axe",   WT::Axe,   14, 70, 0,  12, 1, 1};
const Weapon kSilverBow  {"Silver Bow",   WT::Bow,   11, 85, 0,  6,  2, 2, bit(MT::Flier)};
const Weapon kGreatbow   {"Greatbow",     WT::Bow,   9,  80, 0,  9,  2, 3, bit(MT::Flier)};
const Weapon kEmberRapier{"Royal Rapier", WT::Sword, 10, 95, 15, 5,  1, 1, bit(MT::Armored) | bit(MT::Cavalry)};
const Weapon kMoonfang   {"Moonfang",     WT::Sword, 9,  95, 25, 2,  1, 1};
const Weapon kTempest    {"Tempest",      WT::Sword, 9,  85, 30, 4,  1, 1};
const Weapon kBraveSpear {"Brave Spear",  WT::Lance, 10, 80, 10, 9,  1, 2};
const Weapon kBolting    {"Bolting",      WT::Tome,  11, 80, 15, 6,  1, 2};
const Weapon kNocturne   {"Nocturne",     WT::Tome,  10, 85, 5,  7,  1, 2};
const Weapon kMend       {"Mend",         WT::Staff, 8,  0,  0,  2,  1, 1};
// The things under the mountain.
const Weapon kGraveBlade {"Grave Blade",  WT::Sword, 8,  85, 0,  6,  1, 1};
const Weapon kFangs      {"Fangs",        WT::Axe,   7,  85, 10, 2,  1, 1};
const Weapon kTalons     {"Talons",       WT::Sword, 8,  90, 10, 4,  1, 1};
const Weapon kSlam       {"Slam",         WT::Axe,   10, 75, 0,  8,  1, 1};
const Weapon kShiv       {"Shiv",         WT::Sword, 7,  90, 15, 3,  1, 1};
const Weapon kSling      {"Sling",        WT::Bow,   6,  80, 0,  3,  2, 2, bit(MT::Flier)};
const Weapon kCinder     {"Cinder Breath",WT::Tome,  7,  85, 0,  5,  1, 2};
const Weapon kCinderflame{"Cinderflame",  WT::Tome,  10, 90, 10, 5,  1, 2};
const Weapon kSunbrand   {"Sunbrand",     WT::Sword, 12, 85, 10, 8,  1, 2};
const Weapon kCrownfire  {"Crownfire",    WT::Tome,  11, 85, 5,  6,  1, 3};
const Weapon kStarfire   {"Starfire",     WT::Tome,  10, 85, 10, 5,  1, 3};
const Weapon kAcid       {"Acid",         WT::Axe,   6,  85, 0,  3,  1, 1};
const Weapon kChillTouch {"Chill Touch",  WT::Tome,  6,  85, 5,  3,  1, 1};
const Weapon kFoxfire    {"Foxfire",      WT::Tome,  9,  90, 10, 4,  1, 2};
const Weapon kHoarfrost  {"Hoarfrost",    WT::Tome,  9,  90, 10, 5,  1, 2};
const Weapon kDragonfire {"Dragonfire",   WT::Tome,  11, 85, 5,  6,  1, 2};
const Weapon kGreatsword {"Greatsword",   WT::Sword, 14, 75, 10, 13, 1, 1};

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
    lv.name = "The Border Fields";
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
    lv.name = "The Ashen City";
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
    lv.name = "Ember Peak";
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
    lv.name = "The Drowned Ford";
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
    lv.name = "The Burning Granary";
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
    lv.name = "Hollowmere";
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
    lv.name = "The Outer Walls";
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
    lv.name = "The Ember Throne";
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
    lv.outro = {
        {"Malrec", "Ha... You think I burned the March because I WANTED to? I was keeping it fed..."},
        {"Rowan", "Keeping what fed?"},
        {"Malrec", "Put it on, little lord. You'll see. You'll be so... warm..."},
        {"", "Malrec falls. The crown does not. It hangs in the air a moment, burning, and then sets itself down on the throne to wait."},
    };
    return lv;
}

// ---- Below the throne: chapters 9-13 ----------------------------------------------------

// Everything that crawls out of the mountain, at a given strength (0 = first met).
Unit monster(const char* cls, int up, int x, int y, AIMode ai = AIMode::Charge) {
    const Team E = Team::Enemy;
    const Stats none{};
    std::string c = cls;
    Unit u;
    //                                                     HP Str Mag Skl Spd Lck Def Res
    if (c == "Skeleton") u = make("Risen", cls, E, MT::Infantry, 13, 5, {28, 12, 0, 11, 10, 0, 8, 2}, none, kGraveBlade, x, y, ai);
    else if (c == "Gazer") u = make("Gazer", cls, E, MT::Flier, 13, 7, {24, 11, 0, 11, 13, 0, 5, 6}, none, kFangs, x, y, ai);
    else if (c == "Goblin") u = make("Goblin", cls, E, MT::Infantry, 13, 6, {27, 12, 0, 12, 13, 4, 6, 3}, none, kShiv, x, y, ai);
    else if (c == "Slinger") u = make("Slinger", cls, E, MT::Infantry, 13, 5, {25, 12, 0, 13, 11, 4, 5, 3}, none, kSling, x, y, ai);
    else if (c == "Sporeling" || c == "Dustcap") u = make(cls, cls, E, MT::Infantry, 14, 4, {36, 13, 0, 8, 5, 0, 11, 3}, none, kSlam, x, y, ai);
    else if (c == "Stalker") u = make("Stalker", cls, E, MT::Infantry, 14, 7, {27, 12, 0, 14, 15, 0, 6, 5}, none, kTalons, x, y, ai);
    else if (c == "Cinder Golem") u = make("Cinder Golem", cls, E, MT::Armored, 14, 4, {38, 14, 0, 9, 4, 0, 12, 4}, none, kSlam, x, y, ai);
    else if (c == "Ooze") u = make("Ooze", cls, E, MT::Infantry, 13, 4, {34, 12, 0, 9, 5, 0, 10, 2}, none, kAcid, x, y, ai);
    else if (c == "Wraith") u = make("Wraith", cls, E, MT::Flier, 13, 6, {24, 0, 11, 12, 12, 0, 4, 10}, none, kChillTouch, x, y, ai);
    else if (c == "Frost Golem") u = make("Frost Golem", cls, E, MT::Armored, 14, 4, {38, 14, 0, 9, 4, 0, 12, 4}, none, kSlam, x, y, ai);
    else if (c == "Drakeling") u = make("Drakeling", cls, E, MT::Infantry, 14, 5, {33, 0, 13, 12, 10, 2, 9, 7}, none, kCinder, x, y, ai);
    else u = make(c == "Sand Worm" ? "Sand Worm" : "Cinder Worm", cls, E, MT::Infantry, 14, 4, {32, 0, 13, 11, 8, 0, 8, 8}, none, kCinder, x, y, ai);
    u.level += up;
    u.stats.hp += up * 2;
    (u.stats.mag ? u.stats.mag : u.stats.str) += up;
    u.stats.skl += up;
    u.stats.spd += up / 2;
    u.stats.def += up / 2;
    u.stats.res += up / 2;
    u.hp = u.stats.hp;
    return u;
}

// The dungeons under the castle, with the dead waking up behind you. Get Rowan to the old stair.
Level vaultsBelow() {
    Level lv;
    lv.name = "The Vaults Below";
    lv.map = Map::fromStrings({
        "#,,,,#,,,F,#,,s,",
        "#,#,,,,,,,,#,,,,",
        "#,#,,###,,,,,,,,",
        ",,,,,#~#,,###,##",
        ",r,,,#~#,,,,,r,,",
        "##,##,,,,r,,,,,,",
        ",,,,,,,#,,,##,##",
        ",,F,,r,#,,,,,,,,",
        "##,#,,##,,#,,,r,",
        ",,,,,,,,,,#,,,,,",
        ",,,,,,,,,,#,,F,,",
    });
    lv.objective = "Rowan reaches the stair";
    lv.escape = true;
    lv.deployMax = 12;
    lv.starts = {{3, 10}, {2, 10}, {4, 10}, {1, 10}, {5, 10}, {3, 9}, {2, 9}, {4, 9}, {1, 9}, {5, 9}, {6, 10}, {6, 9}};
    const Team E = Team::Enemy;
    auto& u = lv.units;
    u.push_back(make("Voss", "Berserker", E, MT::Infantry, 15, 5, {42, 14, 0, 11, 11, 2, 10, 4}, Stats{}, kKillerAxe, 14, 1,
                     AIMode::Hold));
    u.back().isBoss = true;
    u.back().bossTalk = {{"Voss", "Nobody leaves the vaults! Forty years I've kept them! NOBODY LEAVES!"},
                         {"Rowan", "The dead are getting up, Voss. I think visiting hours are over."}};
    u.push_back(make("Jory", "Duelist", E, MT::Infantry, 12, 6, {30, 11, 0, 14, 15, 8, 7, 4},
                     {75, 45, 5, 55, 60, 55, 25, 25}, kSilverSword, 11, 5, AIMode::Hold));
    u.back().recruitTalk = {
        {"Jory", "S-stop there! I'm the turnkey. I've got... I've got all the keys."},
        {"Rowan", "Then you're the most important man in the castle. How many are still locked in?"},
        {"Jory", "Forty. I know all their names. I say them at night so somebody has."},
        {"Rowan", "Then let's go and say them in daylight."},
        {"Jory", "...I've been waiting eleven months for someone to order me to do that."},
    };
    u.push_back(monster("Skeleton", 0, 5, 6));
    u.push_back(monster("Skeleton", 0, 2, 6, AIMode::InRange));
    u.push_back(monster("Skeleton", 0, 8, 8, AIMode::InRange));
    u.push_back(monster("Skeleton", 0, 9, 4, AIMode::InRange));
    u.push_back(monster("Skeleton", 0, 3, 3, AIMode::InRange));
    u.push_back(monster("Skeleton", 0, 12, 7, AIMode::InRange));
    u.push_back(monster("Gazer", 0, 8, 2, AIMode::InRange));
    u.push_back(monster("Gazer", 0, 13, 9));
    u.push_back(monster("Gazer", 0, 6, 0, AIMode::InRange));
    u.push_back(monster("Sporeling", 0, 13, 2, AIMode::InRange));
    u.push_back(monster("Sporeling", 0, 3, 1, AIMode::InRange));
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(2, monster("Skeleton", 0, 0, 7));
    wave(3, monster("Skeleton", 0, 0, 10));
    wave(3, monster("Gazer", 0, 9, 10));
    wave(4, monster("Skeleton", 0, 0, 9));
    wave(5, monster("Skeleton", 1, 0, 10));
    wave(5, monster("Gazer", 1, 15, 10));
    wave(6, monster("Skeleton", 1, 4, 10));
    wave(7, monster("Skeleton", 1, 0, 9));
    wave(7, monster("Skeleton", 1, 9, 10));
    lv.joiners.push_back(make("Aldric", "Crusader", Team::Player, MT::Infantry, 13, 5, {36, 14, 0, 12, 10, 6, 12, 6},
                              {85, 50, 5, 40, 35, 35, 40, 25}, kSilverSword, 0, 0));
    lv.intro = {
        {"", "Under the castle, the vaults go down and down. The cells are full. So, it turns out, are the crypts."},
        {"Aldric", "Whoever you are, that was a splendid kick to that door. Lord Aldric. Have you a spare sword?"},
        {"Dain", "My lord...!"},
        {"Sable", "Chat later! The crypt doors are opening. From the INSIDE."},
        {"Nia", "Those are soldiers. They've been dead for years. It's the crown. It's calling them up."},
        {"Rowan", "We can't fight a graveyard. There's an old stair in the northeast. Get me to it, and we all get out."},
    };
    lv.outro = {
        {"Rowan", "Everyone through! Garrick, the door!"},
        {"Garrick", "It's shut, my lord. It's... knocking."},
        {"Aldric", "They'll follow the crown wherever it goes. Best we take it somewhere it can be finished."},
    };
    return lv;
}

// Goblin tunnels under the mountain, lit by glowcaps. Skrag sells passage, and passers-by.
Level glowcapWarrens() {
    Level lv;
    lv.name = "The Glowcap Warrens";
    lv.map = Map::fromStrings({
        "####,,,,,,###,,#",
        "#V,,g,,T,,g,#,,#",
        "##,##g,,,g##,,g#",
        ",,,,,##,##,,,g,,",
        ",g,,,,,,,,,,#,,,",
        "##,~~~,g,,~~##,#",
        ",,,~~~,,,,~~~,,,",
        ",g,,~,,##,,~,,g,",
        ",,,g,,,##,g,,,,V",
        "#,,,,,,,,,,,,,,#",
        "##,,,,,,,,,,,,##",
    });
    lv.objective = "Defeat the boss";
    lv.deployMax = 12;
    lv.starts = {{7, 10}, {6, 10}, {8, 10}, {5, 10}, {9, 10}, {7, 9}, {6, 9}, {8, 9}, {5, 9}, {9, 9}, {4, 10}, {10, 10}};
    const Team E = Team::Enemy;
    auto& u = lv.units;
    u.push_back(make("Skrag", "Goblin Chief", E, MT::Infantry, 16, 5, {46, 16, 0, 13, 12, 5, 11, 6}, Stats{}, kSilverAxe, 7, 1,
                     AIMode::Hold));
    u.back().isBoss = true;
    u.back().bossTalk = {{"Skrag", "Crown-thing pays Skrag! Crown-thing says bring it WARM ones! You look very warm!"},
                         {"Rowan", "I've had a long week. Try me."}};
    u.push_back(make("Grub", "Goblin", E, MT::Infantry, 12, 6, {27, 11, 0, 13, 15, 12, 6, 4},
                     {70, 45, 5, 55, 60, 75, 25, 25}, kShiv, 9, 6, AIMode::Hold));
    u.back().recruitTalk = {
        {"Grub", "Halt! Is Grub! Grub is very scary guard!"},
        {"Rowan", "You're holding that knife by the wrong end."},
        {"Grub", "...Grub knows. Nobody tells Grub. They just laugh. Why you tell Grub?"},
        {"Rowan", "Because you'd cut yourself. Have you eaten?"},
        {"Grub", "Has Grub... nobody ever... YES. NO. Grub is coming with you."},
    };
    u.push_back(make("Tavik", "Blademaster", E, MT::Infantry, 14, 6, {37, 15, 0, 14, 13, 5, 9, 3},
                     {85, 55, 0, 50, 45, 30, 30, 15}, kGreatsword, 3, 4, AIMode::Hold));
    u.back().recruitTalk = {
        {"Tavik", "Another one for the pit. I am sorry. They let one fighter live each night."},
        {"Rowan", "How many of us would you need, to stop having to choose?"},
        {"Tavik", "...No one has ever come down here as a WE before."},
        {"Tavik", "Two hundred and six fights. I would like to pick the next one myself."},
    };
    u.push_back(monster("Goblin", 1, 6, 6));
    u.push_back(monster("Goblin", 1, 12, 7));
    u.push_back(monster("Goblin", 2, 6, 2, AIMode::InRange));
    u.push_back(monster("Goblin", 2, 8, 2, AIMode::InRange));
    u.push_back(monster("Goblin", 1, 14, 4, AIMode::Raider));
    u.push_back(monster("Goblin", 1, 0, 3, AIMode::Raider));
    u.push_back(monster("Slinger", 2, 5, 1, AIMode::InRange));
    u.push_back(monster("Slinger", 2, 9, 1, AIMode::InRange));
    u.push_back(monster("Slinger", 1, 7, 4, AIMode::InRange));
    u.push_back(monster("Sporeling", 2, 1, 7, AIMode::InRange));
    u.push_back(monster("Sporeling", 2, 14, 7, AIMode::InRange));
    u.push_back(monster("Sporeling", 2, 7, 2, AIMode::Hold));
    u.push_back(monster("Gazer", 2, 13, 1));
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(3, monster("Goblin", 2, 0, 6));
    wave(3, monster("Goblin", 2, 15, 6));
    wave(5, monster("Skeleton", 3, 4, 10));
    wave(5, monster("Skeleton", 3, 11, 10));
    lv.villages = {
        {1, 1, "Hermit's Tonic", 0, 6, "Visitors! I've been down here since the old queen. Drink this. It's mostly not mushroom."},
        {15, 8, "Smith's Forge", -1, 3, "Goblins make terrible knives. I should know, I sell to them. Yours I'll do properly."},
    };
    lv.intro = {
        {"", "The old road runs under the mountain's roots, through caverns lit by glowing fungus. Somebody down here is singing. Badly."},
        {"Tobin", "Goblins. I thought goblins were something my gran made up so I'd come in at night."},
        {"Aldric", "They sell people to the pit, and the pit sells to the crown. There's a man at the west side with a greatsword. He isn't here by choice."},
        {"Quill", "And that small one by the water? He's guarding a puddle."},
        {"Rowan", "Two people to talk to, then. And one to stop."},
    };
    lv.outro = {
        {"Skrag", "Skrag is... dead? Rude. Very rude."},
        {"", "With the chief gone, the goblins hold a brief election. It is won by a mushroom."},
        {"Rowan", "We should leave before the coronation."},
    };
    return lv;
}

// The burning slope of Ember Peak. Rivers of lava, three crossings, and Aurex's queen on the ridge.
Level ashRoad() {
    Level lv;
    lv.name = "The Ash Road";
    lv.map = Map::fromStrings({
        "mm^^aaFaTaFaa^^m",
        "m^^aaa#===#aaa^m",
        "m^aar#aa=a#raa^m",
        "^aaaaaaa=aaaaaa^",
        "lllaaall=llaaall",
        "llaaaall=llaaaal",
        "aaaFaall=llaFaaa",
        "aVaaaaal=laaaaaa",
        "aaaraaaa=aaaraVa",
        "maaaaaaa=aaaaaam",
        "mmaaaaaa=aaaaamm",
    });
    lv.objective = "Defeat the boss";
    lv.deployMax = 12;
    lv.starts = {{8, 10}, {7, 10}, {9, 10}, {6, 10}, {10, 10}, {8, 9}, {7, 9}, {9, 9}, {6, 9}, {10, 9}, {5, 10}, {11, 10}};
    const Team E = Team::Enemy;
    auto& u = lv.units;
    u.push_back(make("Veyra", "Cinder Queen", E, MT::Infantry, 17, 5, {46, 0, 16, 15, 14, 6, 9, 15}, Stats{}, kCinderflame, 8, 0,
                     AIMode::Hold));
    u.back().isBoss = true;
    u.back().bossTalk = {{"Veyra", "My husband has been so cold. Every king we send him burns up so quickly. You look like you'd last."},
                         {"Rowan", "Malrec was never the king at all, was he? He was the firewood."},
                         {"Veyra", "They all are, dear."}};
    u.push_back(make("Vesper", "Warlock", E, MT::Infantry, 14, 5, {29, 0, 15, 13, 13, 6, 5, 12},
                     {60, 5, 60, 50, 50, 35, 15, 50}, kNocturne, 4, 3, AIMode::InRange));
    u.back().recruitTalk = {
        {"Vesper", "Don't come closer. I'm good at this. I'm so tired of being good at this."},
        {"Rowan", "You were one of Ozric's students. The late one."},
        {"Vesper", "...He told people about me?"},
        {"Rowan", "He never stopped looking. He just didn't know where to look."},
        {"Vesper", "Then I suppose I'd better go and be shouted at. I have missed it terribly."},
    };
    u.push_back(monster("Fire Worm", 0, 8, 4, AIMode::InRange));
    u.push_back(monster("Fire Worm", 1, 11, 3, AIMode::InRange));
    u.push_back(monster("Fire Worm", 1, 5, 2 + 1, AIMode::InRange));
    u.push_back(monster("Cinder Golem", 1, 7, 1, AIMode::Hold));
    u.push_back(monster("Cinder Golem", 1, 9, 1, AIMode::Hold));
    u.push_back(monster("Skeleton", 1, 3, 5));
    u.push_back(monster("Skeleton", 1, 12, 5));
    u.push_back(monster("Skeleton", 1, 8, 6));
    u.push_back(monster("Gazer", 1, 1, 4));
    u.push_back(monster("Gazer", 1, 14, 4));
    u.push_back(monster("Gazer", 2, 6, 2, AIMode::InRange));
    u.push_back(make("Ronin", "Ronin", E, MT::Infantry, 16, 5, {36, 14, 0, 16, 15, 5, 9, 4}, Stats{}, kKillingEdge, 12, 3,
                     AIMode::InRange));
    u.push_back(make("Necromancer", "Necromancer", E, MT::Infantry, 16, 5, {33, 0, 14, 12, 10, 3, 6, 12}, Stats{}, kFlux, 10, 0,
                     AIMode::InRange));
    u.push_back(make("Raider", "Goblin", E, MT::Infantry, 14, 6, {28, 12, 0, 12, 13, 4, 6, 3}, Stats{}, kShiv, 13, 6,
                     AIMode::Raider));
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(3, monster("Skeleton", 2, 0, 8));
    wave(3, monster("Skeleton", 2, 15, 7));
    wave(5, monster("Gazer", 2, 0, 3));
    wave(5, monster("Fire Worm", 1, 5, 4));
    lv.villages = {
        {1, 7, "Ember Charm", 7, 4, "Everyone else has fled. Somebody had to stay and feed the cats. Take this, it keeps the sparks off."},
        {14, 8, "Smith's Forge", -1, 3, "I've had this forge burning off the mountain for years. Free heat! Seems a bit less funny now."},
    };
    lv.joiners.push_back(make("Sylvi", "Sentinel", Team::Player, MT::Infantry, 15, 6, {30, 14, 4, 16, 15, 7, 6, 9},
                              {65, 50, 15, 55, 50, 40, 15, 35}, kGreatbow, 0, 0));
    lv.intro = {
        {"", "They come out onto the mountain's burning side. Below them, far off, every lantern in the March has gone out."},
        {"Sylvi", "Turn back. ...No? Good. I have been saying that for two hundred years, and I was starting to hope someone would say no."},
        {"Rowan", "Two hundred?"},
        {"Sylvi", "I guard the door. I was told to wait until my king came out. That's his queen on the ridge. She got tired of waiting."},
        {"Ozric", "That girl with the skull staff. On the left. That's... that's my... Rowan. Talk to her. PLEASE."},
        {"Rowan", "Three crossings. We go together, and nobody touches the orange parts."},
    };
    lv.outro = {
        {"Veyra", "Oh. It's quiet. I'd forgotten it could be quiet..."},
        {"Sylvi", "Sleep, Vey. I'll tell him you waited."},
        {"", "Behind the ridge, a door the size of a cathedral stands open. It has never been locked. There is no cave behind it. There is no anything behind it."},
        {"Tobin", "Why are there STARS in there?"},
    };
    return lv;
}

// Through the dark portal: a dead red world under two moons, where the crown's fire was born. Everything
// is lighter here, and four black gates are all one gate.
Level redWorld() {
    Level lv;
    lv.name = "The Red World";
    lv.map = Map::fromStrings({
        "^^m..P#...#P.m^^",
        "^m....#.T.#...m^",
        "m....##.=.##...m",
        ".....r..=..r....",
        "..mm....F....m..",
        "^^^^^..^^^..^^^^",
        "^^^^...^^^...^^^",
        "..r..........r..",
        ".P....F..F....P.",
        "m..............m",
        "mm............mm",
    });
    lv.objective = "Defeat the boss";
    lv.deployMax = 12;
    lv.moveBonus = 1;
    lv.starts = {{8, 10}, {7, 10}, {9, 10}, {6, 10}, {10, 10}, {8, 9}, {7, 9}, {9, 9}, {6, 9}, {10, 9}, {5, 10}, {11, 10}};
    const Team E = Team::Enemy;
    auto& u = lv.units;
    u.push_back(make("Ommat", "Watcher", E, MT::Flier, 17, 6, {56, 0, 16, 15, 12, 6, 12, 14}, Stats{}, kStarfire, 8, 1,
                     AIMode::Hold));
    u.back().isBoss = true;
    u.back().bossTalk = {{"Ommat", "SMALL WARM THINGS. YOU CAME THROUGH THE HOLE. SOMETHING OF OURS FELL DOWN IT ONCE."},
                         {"Rowan", "Something... warm?"},
                         {"Ommat", "A HATCHLING. IT WAS COLD AND IT WAS LOST. WE HEAR IT CRYING. WE DO NOT GO. WE WATCH."},
                         {"Rowan", "It's been crying for two hundred years. And you just WATCHED?"}};
    u.push_back(make("Blink", "Blinkling", E, MT::Flier, 14, 8, {27, 13, 2, 14, 18, 14, 7, 10},
                     {65, 45, 5, 50, 65, 70, 20, 40}, kFangs, 10, 4, AIMode::Hold));
    u.back().recruitTalk = {
        {"Blink", "..."},
        {"Rowan", "Hello. You're not attacking us. Are you all right?"},
        {"Blink", "...?"},
        {"Rowan", "I'm Rowan. You've got a very large eye. I mean that kindly."},
        {"Blink", "...!!!"},
        {"", "It does a loop in the air, flies into Rowan's face, and refuses to leave."},
    };
    u.push_back(monster("Gazer", 3, 5, 4));
    u.push_back(monster("Gazer", 3, 11, 4));
    u.push_back(monster("Gazer", 3, 3, 1, AIMode::InRange));
    u.push_back(monster("Gazer", 3, 13, 2, AIMode::InRange));
    u.push_back(monster("Gazer", 3, 8, 4, AIMode::InRange));
    u.push_back(monster("Dustcap", 3, 6, 6, AIMode::InRange));
    u.push_back(monster("Dustcap", 3, 10, 6, AIMode::InRange));
    u.push_back(monster("Dustcap", 4, 8, 2, AIMode::Hold));
    u.push_back(monster("Sand Worm", 3, 4, 2, AIMode::InRange));
    u.push_back(monster("Sand Worm", 3, 11, 1, AIMode::InRange));
    u.push_back(monster("Stalker", 2, 2, 7));
    u.push_back(monster("Stalker", 2, 13, 8));
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(3, monster("Gazer", 3, 1, 8));
    wave(3, monster("Gazer", 3, 14, 8));
    wave(5, monster("Stalker", 3, 1, 8));
    wave(5, monster("Sand Worm", 3, 14, 8));
    lv.intro = {
        {"", "They step through the dark, one by one, holding hands like children. There is no sound. Then there is a great deal of sky."},
        {"Tobin", "There are two moons. Garrick. There are TWO MOONS."},
        {"Garrick", "I can count, lad. ...I jumped just now. In full plate. I went over Elsa."},
        {"Elsa", "Everything's lighter here! We'll all move further. Mind the landings."},
        {"Sylvi", "This is where it fell from. The warm thing. Aurex never told me it was so... empty."},
        {"Sable", "I've thrown a rock in that black gate. It came out of that one. And that one. It's all the same gate!"},
        {"Rowan", "Then so can we. There's another way through, past that enormous eye. Of course it's past the enormous eye."},
    };
    lv.outro = {
        {"Ommat", "SMALL WARM THINGS. IF YOU FIND OUR HATCHLING..."},
        {"Rowan", "It has burned half my country."},
        {"Ommat", "IT ONLY EVER WANTED TO BE LET SLEEP. NONE OF THEM WOULD LET GO OF IT."},
        {"Rowan", "...Then I'll let it sleep. I promise."},
    };
    return lv;
}

// The chamber where the crown was made. The First King, and then the thing he bargained with.
Level heartOfTheMountain() {
    Level lv;
    lv.name = "The Heart of the Mountain";
    lv.map = Map::fromStrings({
        "^^^lll#,,,#ll^^^",
        "^^lll#,,T,,#ll^^",
        "^lll,,,,,,,,,ll^",
        "^ll,,F,ll,ll,F,^",
        "^l,,,,,ll,ll,,,^",
        "^ll,rl,,,,,lr,l^",
        "ll,,ll,,F,,ll,ll",
        "l,,,ll,,,,,ll,,l",
        ",,,,,ll,,,ll,,,,",
        ",,,F,,,,,,,,F,,,",
        ",,,,,,,,,,,,,,,,",
    });
    lv.objective = "Defeat the First King";
    lv.deployMax = 14;
    lv.starts = {{8, 10}, {7, 10}, {9, 10}, {6, 10}, {10, 10}, {8, 9}, {7, 9}, {9, 9},
                 {6, 9}, {10, 9}, {5, 10}, {11, 10}, {5, 9}, {11, 9}};
    const Team E = Team::Enemy;
    auto& u = lv.units;
    u.push_back(make("Aurex", "First King", E, MT::Infantry, 18, 5, {52, 18, 0, 15, 13, 8, 13, 10}, Stats{}, kSunbrand, 8, 1,
                     AIMode::Hold));
    u.back().isBoss = true;
    u.back().bossTalk = {{"Aurex", "Is that the crown I hear? Bring it here. I was going to take it off. I was only going to rest a moment."},
                         {"Rowan", "How long have you been trying, Majesty?"},
                         {"Aurex", "What year is it?"}};
    u.push_back(monster("Skeleton", 4, 6, 2, AIMode::InRange));
    u.push_back(monster("Skeleton", 4, 10, 2, AIMode::InRange));
    u.push_back(monster("Skeleton", 3, 6, 5));
    u.push_back(monster("Skeleton", 3, 10, 5));
    u.push_back(monster("Fire Worm", 3, 8, 2, AIMode::InRange));
    u.push_back(monster("Fire Worm", 3, 4, 3, AIMode::InRange));
    u.push_back(monster("Fire Worm", 3, 13, 4, AIMode::InRange));
    u.push_back(monster("Gazer", 3, 3, 6));
    u.push_back(monster("Gazer", 3, 13, 6));
    u.push_back(monster("Sporeling", 4, 8, 6, AIMode::Hold));
    u.push_back(make("Ronin", "Ronin", E, MT::Infantry, 17, 5, {38, 15, 0, 17, 16, 5, 10, 5}, Stats{}, kKillingEdge, 9, 4,
                     AIMode::InRange));
    u.push_back(make("Necromancer", "Necromancer", E, MT::Infantry, 17, 5, {35, 0, 15, 13, 11, 3, 7, 13}, Stats{}, kNocturne, 6, 1,
                     AIMode::InRange));
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(3, monster("Skeleton", 3, 0, 9));
    wave(3, monster("Skeleton", 3, 15, 9));
    wave(5, monster("Gazer", 4, 2, 3));
    wave(5, monster("Gazer", 4, 13, 3));
    wave(6, monster("Fire Worm", 3, 4, 5));

    // When Aurex falls, what was wearing him gets up.
    Unit maw = make("Cindermaw", "Great Worm", E, MT::Infantry, 20, 3, {62, 0, 18, 13, 9, 0, 12, 12}, Stats{}, kCrownfire, 8, 1);
    maw.isBoss = true;
    lv.finalForm = {maw};
    lv.riseTalk = {
        {"Aurex", "Ah... It's off. Is that snow? I can hear snow..."},
        {"", "The First King smiles, and is only bones. The crown rolls from his hand, and it does not stop rolling."},
        {"Elsa", "Rowan? The lava's getting up."},
        {"", "It has no name. The old songs call it Cindermaw. It is what was warm, that winter. It is what the crown was tied to."},
        {"Garrick", "Shields! Everyone behind me!"},
        {"Rowan", "No, Garrick. Beside you. EVERYONE!"},
    };
    lv.intro = {
        {"", "The second portal lets them out where they began: under Ember Peak, in the one room with no other door. The heart of the mountain. It beats."},
        {"Sylvi", "There he is. He looks just the same. Oh, that's the worst thing about it."},
        {"Mira", "All right there? You've gone quiet."},
        {"Rowan", "Counting. We were eight, when we started. Look at us."},
        {"Sable", "If anyone makes a speech, I'm stealing their boots."},
        {"Rowan", "No speech. Let's go home. It's just that home is on the other side of him."},
    };
    return lv;
}

// ---- Side roads: chapters added later. They sit in the middle of the story (see kPlayOrder), but are
// numbered from 13 on so that older saves still open on the right chapter.

// Under Malrec's castle, the night before the throne room. Sludge slows everyone who can't fly.
Level kingsDrains() {
    Level lv;
    lv.name = "The King's Drains";
    lv.map = Map::fromStrings({
        "#,,,#,,,,,#,,,,#",
        "#,F,#,,r,,#,,T,#",
        "#,,,,,,,,,,,,,,#",
        "##,##,####,##,##",
        "dddddddddddddddd",
        "ddd,ddddddd,dddd",
        "##,###,,###,##,#",
        ",,,,,#,V#,,,,,,,",
        ",r,,,#,,#,,F,,r,",
        ",,,,,,,,,,,,,,,,",
        ",,,,#,,,,,,#,,,,",
    });
    lv.objective = "Defeat the boss";
    lv.starts = {{7, 10}, {8, 10}, {6, 10}, {5, 10}, {9, 10}, {10, 10}, {7, 9}, {8, 9}, {6, 9}, {9, 9}, {5, 9}, {10, 9},
                 {4, 9}, {11, 9}, {3, 9}, {12, 9}, {3, 10}, {12, 10}, {2, 10}, {13, 10}, {2, 9}, {13, 9}};
    const Team E = Team::Enemy;
    auto& u = lv.units;
    u.push_back(make("The Gulp", "Ooze King", E, MT::Infantry, 13, 4, {42, 13, 0, 9, 5, 0, 11, 2}, Stats{}, kAcid, 13, 1,
                     AIMode::Hold));
    u.back().isBoss = true;
    u.back().bossTalk = {{"The Gulp", "...glorp."},
                         {"Sable", "That's the crown from the east wing. I LOOKED for that crown."},
                         {"Rowan", "It's wearing half the castle. Elsa! Does it mind fire?"},
                         {"The Gulp", "GLORP."}};
    u.push_back(monster("Ooze", -3, 3, 5, AIMode::InRange));
    u.push_back(monster("Ooze", -3, 8, 4, AIMode::InRange));
    u.push_back(monster("Ooze", -3, 11, 5, AIMode::InRange));
    u.push_back(monster("Ooze", -2, 6, 2, AIMode::InRange));
    u.push_back(monster("Ooze", -2, 11, 1, AIMode::Hold));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 9, 5, {29, 11, 0, 7, 8, 0, 5, 1}, Stats{}, kSteelAxe, 1, 7, AIMode::Raider));
    u.push_back(make("Brigand", "Brigand", E, MT::Infantry, 9, 5, {29, 11, 0, 7, 8, 0, 5, 1}, Stats{}, kHandAxe, 14, 7));
    u.push_back(make("Mercenary", "Mercenary", E, MT::Infantry, 9, 5, {28, 10, 0, 12, 11, 2, 6, 2}, Stats{}, kSteelSword, 2, 3, AIMode::InRange));
    u.push_back(make("Berserker", "Berserker", E, MT::Infantry, 10, 5, {33, 12, 0, 8, 9, 0, 6, 1}, Stats{}, kKillerAxe, 2, 1, AIMode::InRange));
    u.push_back(make("Shaman", "Shaman", E, MT::Infantry, 9, 5, {24, 0, 10, 9, 8, 1, 4, 9}, Stats{}, kFlux, 8, 1, AIMode::InRange));
    u.push_back(make("Archer", "Archer", E, MT::Infantry, 9, 5, {25, 9, 0, 11, 9, 1, 5, 3}, Stats{}, kIronBow, 13, 2, AIMode::InRange));
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(3, monster("Ooze", -3, 0, 4));
    wave(3, monster("Ooze", -3, 15, 4));
    wave(5, monster("Ooze", -2, 7, 4));
    lv.villages = {
        {7, 7, "Speedwings", 4, 2, "A visitor! Rat-catcher royal, at your service. Take my running shoes. You'll want them, with what's upstairs."},
    };
    lv.intro = {
        {"", "The wall is theirs, but the inner gate is a foot of iron, and it opens from the inside. There is one other way in."},
        {"Sable", "The King's Drains. I've used them twice. You get used to the smell. That's a lie, you don't."},
        {"Garrick", "My lord, I have fought in snow, in fire and in a swamp. I would like it noted that I am fighting in THIS."},
        {"Elsa", "The green stuff's slow going. And some of the green stuff is, um. Looking at us."},
        {"Rowan", "There's a grate in the northeast that comes up behind the gate. Straight through, quick as we can, and nobody swallow anything."},
    };
    lv.outro = {
        {"", "The Gulp comes apart with a sigh. It leaves behind a crown, eleven odd boots and a very surprised cat."},
        {"Sable", "Grate's open. Give me a hundred breaths and I'll have that gate up from the inside."},
        {"Mira", "Rowan. You've got a bit of... no. No, it's everywhere. Never mind."},
        {"Rowan", "Somebody has to go and meet a king looking like this."},
    };
    return lv;
}

// The drowned graveyard at the mountain's foot. Hold the island until dawn, or put the gravekeeper to rest.
Level weepingMire() {
    Level lv;
    lv.name = "The Weeping Mire";
    lv.map = Map::fromStrings({
        "~~f..G...G..f~~~",
        "~f..G..T..G..f~~",
        "~..~~..=..~~...~",
        "...~~~.=.~~~.G..",
        "G.f.~~~=~~~.f...",
        "..G....=....G..f",
        "f...F..=..F.....",
        "...~~.....~~..G.",
        "V.~~~f...f~~~..V",
        "..~~.......~~...",
        "f..............f",
    });
    lv.objective = "Last 7 turns, or defeat the boss";
    lv.surviveTurns = 7;
    lv.deployMax = 12;
    lv.starts = {{7, 7}, {6, 7}, {8, 7}, {7, 6}, {6, 6}, {8, 6}, {5, 6}, {9, 6}, {5, 7}, {9, 7}, {6, 8}, {8, 8}};
    const Team E = Team::Enemy;
    auto& u = lv.units;
    u.push_back(make("Hollin", "Gravekeeper", E, MT::Infantry, 16, 5, {54, 0, 14, 13, 11, 3, 13, 17}, Stats{}, kNocturne, 7, 1,
                     AIMode::Hold));
    u.back().isBoss = true;
    u.back().bossTalk = {{"Hollin", "Nine hundred and four, I've buried. Nine hundred and four, and they WILL not stay put."},
                         {"Rowan", "Sir... when did you last go home?"},
                         {"Hollin", "When it's done, lad. When it's done. Mind the edge, that one's yours."}};
    u.push_back(make("Maren", "Lightbearer", E, MT::Flier, 14, 6, {28, 0, 14, 13, 13, 10, 5, 13},
                     {55, 5, 55, 50, 55, 60, 15, 55}, kFoxfire, 12, 6, AIMode::Hold));
    u.back().recruitTalk = {
        {"Maren", "This way! The path's this way. Mind the soft ground. Everyone always... oh. You can see me."},
        {"Rowan", "I can. It's a good lamp. How long have you been out here with it?"},
        {"Maren", "Papa kept the lights on the causeway. He was ill one night, so I went. There was a cart, stuck out on the ice. I got them all in."},
        {"Rowan", "All of them?"},
        {"Maren", "All of them. ...I've never worked out why nobody comes for me."},
        {"Rowan", "Well. We're a bit late. But we came."},
        {"Maren", "...Oh. Then you'd better stay close behind me. It's ever so dark where you're going."},
    };
    u.push_back(monster("Wraith", 0, 7, 3, AIMode::InRange));
    u.push_back(monster("Wraith", 0, 2, 4));
    u.push_back(monster("Wraith", 0, 13, 4));
    u.push_back(monster("Wraith", 1, 5, 1, AIMode::InRange));
    u.push_back(monster("Wraith", 1, 9, 1, AIMode::InRange));
    u.push_back(monster("Skeleton", 0, 4, 0, AIMode::InRange));
    u.push_back(monster("Skeleton", 0, 10, 0, AIMode::InRange));
    u.push_back(monster("Skeleton", 0, 0, 6));
    u.push_back(monster("Skeleton", 0, 15, 6));
    u.push_back(make("Ghoul", "Skeleton", E, MT::Infantry, 14, 5, {28, 12, 0, 12, 12, 0, 6, 3}, Stats{}, kShiv, 1, 10, AIMode::Raider));
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(2, monster("Skeleton", 0, 13, 9));
    wave(3, monster("Wraith", 0, 0, 3));
    wave(3, monster("Wraith", 0, 15, 3));
    wave(4, monster("Skeleton", 1, 5, 10));
    wave(4, monster("Skeleton", 1, 10, 10));
    wave(5, monster("Wraith", 1, 3, 8));
    wave(5, monster("Wraith", 1, 12, 8));
    wave(6, monster("Skeleton", 1, 7, 2));
    lv.villages = {
        {0, 8, "Spirit Dust", 2, 2, "I keep my shutters closed and I don't answer. You knocked, though. They never knock. Here, for your trouble."},
        {15, 8, "Talisman", 7, 3, "My gran wore this against the mire. She lived to ninety-one. It was the stairs that got her."},
    };
    lv.intro = {
        {"", "The Warrens let them out on the wrong side of the mountain, at dusk, in a graveyard that is mostly water."},
        {"Aldric", "The Weeping Mire. The first kings buried their armies here. It was dry land at the time."},
        {"Tobin", "There's lights out there. Little ones. They're bobbing. Why are they BOBBING?"},
        {"Nia", "They only walk at night. If we can hold on until the sun comes up, I think they'll have to lie down."},
        {"Mira", "Or we could cross and have a word with whoever is ringing that bell."},
        {"Rowan", "Backs together, on the high ground. And there's a girl with a lamp to the east. She doesn't look like the others. I'd like to talk to her."},
    };
    lv.outro = {
        {"", "The sun comes up. All over the mire, the dead look at it, and remember what it means, and go back to bed."},
        {"Hollin", "Is that morning? ...Well. I'll just put my shovel away."},
        {"Maren", "Goodnight, Mister Hollin."},
        {"Rowan", "There's one path up from here. And it's snowing on it."},
    };
    return lv;
}

// The north face, where Aurex's winter never ended. Ice gives no footing: +20 to be hit, slow for horses and plate.
Level icyPeaks() {
    Level lv;
    lv.name = "The Peaks of Long Winter";
    lv.map = Map::fromStrings({
        "^^^m..iii..m^^^^",
        "^^m..#iTi#...m^^",
        "^m..F#i=i#F...m^",
        "^....iiiii....^^",
        "^^^..iiiii..^^^^",
        "V.^^...i...^^...",
        "...^f.iii.f^...V",
        "m....iiiii.....m",
        "mf...iiiii..f..m",
        "m......i.......f",
        "mm............mm",
    });
    lv.objective = "Defeat the boss";
    lv.deployMax = 12;
    lv.starts = {{7, 10}, {6, 10}, {8, 10}, {5, 10}, {9, 10}, {7, 9}, {6, 9}, {8, 9}, {5, 9}, {9, 9}, {4, 10}, {10, 10}};
    const Team E = Team::Enemy;
    auto& u = lv.units;
    u.push_back(make("Winter", "Winter Queen", E, MT::Infantry, 17, 5, {45, 0, 15, 15, 13, 6, 9, 15}, Stats{}, kHoarfrost, 7, 1,
                     AIMode::Hold));
    u.back().isBoss = true;
    u.back().bossTalk = {{"Winter", "A king climbed up here once, and begged me to stop. I told him I was only a season."},
                         {"Rowan", "What did he say?"},
                         {"Winter", "That he would find something warmer. He did, didn't he? I have been so angry, and I have forgotten how to end."}};
    u.push_back(monster("Frost Golem", 0, 6, 2, AIMode::Hold));
    u.push_back(monster("Frost Golem", 0, 8, 2, AIMode::Hold));
    u.push_back(monster("Frost Golem", 0, 7, 5, AIMode::InRange));
    u.push_back(monster("Skeleton", 1, 4, 4, AIMode::InRange));
    u.push_back(monster("Skeleton", 1, 10, 4, AIMode::InRange));
    u.push_back(monster("Skeleton", 1, 1, 6, AIMode::Raider));
    u.push_back(monster("Skeleton", 1, 13, 5, AIMode::Raider));
    u.push_back(monster("Wraith", 1, 3, 3, AIMode::InRange));
    u.push_back(monster("Wraith", 1, 12, 3, AIMode::InRange));
    u.push_back(monster("Wraith", 1, 7, 3, AIMode::InRange));
    u.push_back(make("Ronin", "Ronin", E, MT::Infantry, 15, 5, {34, 13, 0, 15, 15, 5, 8, 4}, Stats{}, kKillingEdge, 5, 6, AIMode::InRange));
    u.push_back(make("Dark Flier", "Dark Flier", E, MT::Flier, 15, 7, {29, 13, 0, 14, 15, 4, 8, 10}, Stats{}, kJavelin, 4, 0));
    u.push_back(make("Dark Flier", "Dark Flier", E, MT::Flier, 15, 7, {29, 13, 0, 14, 15, 4, 8, 10}, Stats{}, kSilverLance, 10, 0));
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(3, monster("Wraith", 1, 0, 6));
    wave(3, monster("Wraith", 1, 15, 5));
    wave(5, monster("Frost Golem", 1, 5, 4));
    lv.villages = {
        {0, 5, "Dracoshield", 6, 2, "We haven't had a guest since the pass froze. That was my grandfather's guest. Take his coat, he won't want it now."},
        {15, 6, "Smith's Forge", -1, 3, "Hah! You try keeping a forge lit up here. Give me that blade, it'll warm my hands."},
    };
    lv.intro = {
        {"", "The path climbs out of the mist, and into the cold. It has been winter on this side of the mountain for two hundred years."},
        {"Pell", "Watch the ice! It's no trouble for me, obviously. But I'd hate to see Garrick go."},
        {"Garrick", "I have excellent balance."},
        {"", "He does not."},
        {"Elsa", "There's somebody at the top, all alone. She's not guarding anything. She's just... sitting there."},
        {"Rowan", "Off the ice where you can. If it comes to a fight on it, you won't be able to dodge."},
    };
    lv.outro = {
        {"Winter", "Oh. Is that... is something dripping?"},
        {"Nia", "It's the eaves. It's thawing. You can stop now."},
        {"Winter", "Is it spring?"},
        {"Rowan", "Nearly. We'll see to the rest."},
        {"", "She closes her eyes, and is only snow. Down in the valley, for the first time in two hundred years, a river starts to talk."},
        {"Quill", "Smoke, up ahead. The mountain's got a mouth. And the road goes in."},
    };
    return lv;
}

// Down through the crater. The dark crust melts back into the lava from turn 3, one ring at a time.
Level caldera() {
    Level lv;
    lv.name = "The Caldera";
    lv.map = Map::fromStrings({
        "^^aaaraaaraaa^^^",
        "^aaalaaaaalaaa^^",
        "^aalllaTalllaaa^",
        "aacccl===lcccaaa",
        "aacccll=llcccaaa",
        "alccccl=lcccclaa",
        "aallccc=cccllaFa",
        "aFallcc=ccllaaaa",
        "Vaaalcc=cclaaaaV",
        "^aaaacc=ccaaaaa^",
        "^^aaaa===aaaaa^^",
    });
    lv.objective = "Defeat the boss";
    lv.deployMax = 12;
    lv.starts = {{7, 10}, {6, 10}, {8, 10}, {5, 10}, {9, 10}, {7, 9}, {4, 10}, {10, 10}, {4, 9}, {10, 9}, {3, 10}, {11, 10}};
    const Team E = Team::Enemy;
    auto& u = lv.units;
    u.push_back(make("Old Scald", "Dragon", E, MT::Infantry, 18, 5, {50, 0, 16, 14, 9, 5, 12, 11}, Stats{}, kDragonfire, 7, 2,
                     AIMode::Hold));
    u.back().isBoss = true;
    u.back().bossTalk = {{"Old Scald", "TWO HUNDRED YEARS. Two hundred years of that thing whimpering in my cellar. And now CALLERS."},
                         {"Rowan", "We're on our way to make it stop, ma'am. If you'd let us by..."},
                         {"Old Scald", "They all say that. The last one wore a hat. I kept the hat."}};
    u.push_back(monster("Drakeling", 0, 7, 4, AIMode::InRange));
    u.push_back(monster("Drakeling", 0, 3, 4, AIMode::InRange));
    u.push_back(monster("Drakeling", 0, 11, 4, AIMode::InRange));
    u.push_back(monster("Drakeling", 1, 5, 1, AIMode::Hold));
    u.push_back(monster("Drakeling", 1, 9, 1, AIMode::Hold));
    u.push_back(monster("Cinder Golem", 0, 7, 3, AIMode::Hold));
    u.push_back(monster("Cinder Golem", 0, 0, 5, AIMode::InRange));
    u.push_back(monster("Fire Worm", 1, 13, 4, AIMode::InRange));
    u.push_back(monster("Fire Worm", 1, 1, 3, AIMode::InRange));
    u.push_back(monster("Gazer", 1, 2, 1));
    u.push_back(monster("Gazer", 1, 12, 1));
    u.push_back(make("Raider", "Goblin", E, MT::Infantry, 14, 6, {28, 12, 0, 12, 13, 4, 6, 3}, Stats{}, kShiv, 14, 5, AIMode::Raider));
    auto wave = [&](int turn, Unit unit) { lv.reinforcements.push_back({turn, unit}); };
    wave(4, monster("Drakeling", 1, 1, 2));
    wave(4, monster("Drakeling", 1, 13, 2));
    wave(6, monster("Gazer", 2, 7, 0));
    lv.villages = {
        {0, 8, "Energy Ring", 1, 2, "I study volcanoes. This one's doing something new, and I should really leave. Take this, my arms are full of notes."},
        {15, 8, "Secret Book", 3, 3, "Found this in the hat of a man who came to see the dragon. The hat's still up there. He isn't."},
    };
    lv.intro = {
        {"", "Inside the mountain's mouth the snow turns to rain, and the rain turns to steam. Below them is a lake of fire with a skin on it."},
        {"Elsa", "See the dark crust with the glowing cracks? It's only cooled on top. It'll hold for a couple of turns, then the edges start to go."},
        {"Garrick", "And if one of us is standing on it?"},
        {"Elsa", "Then you'll jump, Garrick. You'll jump very well."},
        {"Tobin", "There's a dragon. Has nobody else mentioned the dragon? I feel like somebody should mention the dragon."},
        {"Rowan", "The causeway's solid all the way. If you leave it, be quick. And be polite. It's her house."},
    };
    lv.outro = {
        {"Old Scald", "Hff. That was... almost exercise. You. Boy. You mean to shut it up? Truly?"},
        {"Rowan", "I mean to let it sleep."},
        {"Old Scald", "Hm. Nobody ever said THAT before. Out through the back. Wipe your feet."},
        {"", "She puts her chin on her claws, and is snoring before they reach the far side."},
    };
    return lv;
}

}  // namespace

int chapterAt(int position) { return kPlayOrder[std::clamp(position, 0, kChapterCount - 1)]; }

int positionOf(int chapter) {
    int i = 0;
    while (i < kChapterCount && kPlayOrder[i] != chapter) ++i;
    return i;
}

// Swaps the army's starting weapons for silver, keeping whatever village forges added. The new names
// don't match the old ones, so running it again (when a chapter restarts) changes nothing.
void openArmory(std::vector<Unit>& army) {
    static const std::pair<const Weapon*, const Weapon*> swaps[] = {
        {&kRapier, &kEmberRapier}, {&kIronSword, &kSilverSword}, {&kSteelSword, &kSilverSword},
        {&kIronLance, &kSilverLance}, {&kSteelLance, &kSilverLance}, {&kIronAxe, &kSilverAxe}, {&kSteelAxe, &kSilverAxe},
        {&kIronBow, &kSilverBow}, {&kLongbow, &kGreatbow}, {&kFire, &kElfire}, {&kFlux, &kNocturne},
        {&kThunder, &kBolting}, {&kTwinDaggers, &kMoonfang}, {&kWoDao, &kTempest}, {&kSpear, &kBraveSpear}, {&kHeal, &kMend},
    };
    for (Unit& u : army) {
        std::string base = u.weapon.name;
        bool forged = !base.empty() && base.back() == '+';
        if (forged) base.pop_back();
        for (auto [from, to] : swaps) {
            if (base != from->name) continue;
            int bonus = forged ? std::max(0, u.weapon.might - from->might) : 0;
            u.weapon = *to;
            u.weapon.might += bonus;
            if (forged) u.weapon.name += "+";
            break;
        }
    }
}

std::vector<Unit> companionsBefore(int chapter) {
    std::vector<Unit> all = startingRoster();
    for (int i = 0, end = positionOf(chapter); i < end; ++i) {
        Level lv = makeLevel(kPlayOrder[i]);
        for (Unit j : lv.joiners) all.push_back(j);
        for (Unit r : lv.units) {
            if (r.recruitTalk.empty()) continue;
            r.team = Team::Player;
            r.recruitTalk.clear();
            all.push_back(r);
        }
    }
    return all;
}

void catchUp(std::vector<Unit>& army, int chapter) {
    static const int floorLevel[kChapterCount] = {1, 3, 4, 6, 7, 9, 10, 12, 13, 14, 16, 17, 17,
                                                   11, 14, 15, 15};  // from here on: the side roads
    for (Unit& u : army) {
        int gained = floorLevel[chapter] - u.level;
        if (gained <= 0) continue;
        for (auto m : kStatMembers) u.stats.*m += (u.growths.*m * gained + 50) / 100;
        u.level += gained;
        u.exp = 0;
        u.hp = u.stats.hp;
    }
}

namespace {

Level buildLevel(int chapter) {
    switch (chapter) {
        case 1: return ashenCity();
        case 2: return emberPeak();
        case 3: return drownedFord();
        case 4: return burningGranary();
        case 5: return hollowmere();
        case 6: return outerWalls();
        case 7: return emberThrone();
        case 8: return vaultsBelow();
        case 9: return glowcapWarrens();
        case 10: return ashRoad();
        case 11: return redWorld();
        case 12: return heartOfTheMountain();
        case kDrains: return kingsDrains();
        case kMire: return weepingMire();
        case kIcyPeaks: return icyPeaks();
        case kCaldera: return caldera();
        default: return borderFields();
    }
}

}  // namespace

Level makeLevel(int chapter) {
    Level lv = buildLevel(chapter);
    lv.name = "Chapter " + std::to_string(positionOf(chapter) + 1) + ": " + lv.name;
    if (positionOf(chapter) > positionOf(kCaldera)) {
        // Three side roads come before these, so the army arrives stronger: their enemies are a level up too.
        auto raise = [](Unit& u) {
            if (u.team != Team::Enemy || !u.recruitTalk.empty()) return;
            ++u.level;
            u.stats.hp += 2;
            ++(u.stats.mag > u.stats.str ? u.stats.mag : u.stats.str);
            ++u.stats.skl;
            u.hp = u.stats.hp;
        };
        for (Unit& u : lv.units) raise(u);
        for (Unit& u : lv.finalForm) raise(u);
        for (Reinforcement& r : lv.reinforcements) raise(r.unit);
    }
    return lv;
}
