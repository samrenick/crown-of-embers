#pragma once
#include "types.h"
#include <string>
#include <vector>

// The campaign's script outside the battles themselves: campfire talks between chapters, exchanges
// between particular fighters, the ending, and each companion's epilogue.

// A campfire conversation. It only plays if everyone in `needs` is in the army.
struct CampScene {
    std::vector<std::string> needs;
    std::vector<Line> lines;
};
std::vector<CampScene> campScenes(int chapter);  // played after clearing `chapter` (0-based)

// What two particular people say the first time they cross blades; empty if they have nothing to say.
std::vector<Line> rivalTalk(const std::string& a, const std::string& b);

// The opening of a new campaign: the last good evening, and the camp before the first battle.
std::vector<Line> prologueHome();
std::vector<Line> prologueCamp();

// The ending, in the order it plays.
std::vector<Line> crownTalk();   // Rowan alone with the crown, before the choice
std::vector<Line> crownTaken();  // the vision if Rowan reaches for it (then the choice comes round again)
std::vector<Line> crownBroken();
std::vector<Line> homecoming();
std::vector<Line> lastWords(bool rin);  // rin: is she at the table?

struct Epilogue {
    const char* title;
    const char* text;
};
Epilogue epilogueFor(const std::string& name);

// Class (and so sprite) of characters who speak without being in the army.
const char* storyClass(const std::string& name);
