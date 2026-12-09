#pragma once
#include "types.h"
#include <iosfwd>
#include <string>
#include <vector>

// Where progress is kept. macOS: ~/Library/Application Support/Crown of Embers/save.txt;
// Windows: %APPDATA%\Crown of Embers\save.txt; Linux: ~/.local/share/crown-of-embers/save.txt.
std::string savePath();

// Plain-text serialization. Strings are written as <length>:<bytes> so names and dialogue can hold anything.
void writeString(std::ostream& out, const std::string& s);
bool readString(std::istream& in, std::string& s);
void writeUnits(std::ostream& out, const std::vector<Unit>& units);
bool readUnits(std::istream& in, std::vector<Unit>& units);
