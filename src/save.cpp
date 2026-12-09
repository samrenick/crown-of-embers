#include "save.h"
#include <cstdlib>
#include <istream>
#include <ostream>

std::string savePath() {
    auto env = [](const char* name) -> std::string {
        const char* v = std::getenv(name);
        return v ? v : "";
    };
#if defined(_WIN32)
    std::string base = env("APPDATA");  // C:\Users\<you>\AppData\Roaming
    if (!base.empty()) return base + "\\Crown of Embers\\save.txt";
#elif defined(__APPLE__)
    std::string home = env("HOME");
    if (!home.empty()) return home + "/Library/Application Support/Crown of Embers/save.txt";
#else
    std::string base = env("XDG_DATA_HOME");
    if (base.empty() && !env("HOME").empty()) base = env("HOME") + "/.local/share";
    if (!base.empty()) return base + "/crown-of-embers/save.txt";
#endif
    return "save.txt";  // no home folder to speak of: next to wherever the game was started
}

void writeString(std::ostream& out, const std::string& s) { out << s.size() << ':' << s << ' '; }

bool readString(std::istream& in, std::string& s) {
    size_t n = 0;
    char colon = 0;
    if (!(in >> n) || !in.get(colon) || colon != ':' || n > (1u << 20)) return false;
    s.resize(n);
    return n == 0 || static_cast<bool>(in.read(&s[0], static_cast<std::streamsize>(n)));
}

namespace {

void writeStats(std::ostream& out, const Stats& s) {
    for (auto m : kStatMembers) out << s.*m << ' ';
}

bool readStats(std::istream& in, Stats& s) {
    for (auto m : kStatMembers)
        if (!(in >> s.*m)) return false;
    return true;
}

void writeLines(std::ostream& out, const std::vector<Line>& lines) {
    out << lines.size() << ' ';
    for (const Line& l : lines) {
        writeString(out, l.speaker);
        writeString(out, l.text);
    }
}

bool readLines(std::istream& in, std::vector<Line>& lines) {
    size_t n = 0;
    if (!(in >> n) || n > 1000) return false;
    lines.resize(n);
    for (Line& l : lines)
        if (!readString(in, l.speaker) || !readString(in, l.text)) return false;
    return true;
}

template <typename E>
bool readEnum(std::istream& in, E& e) {
    int v = 0;
    if (!(in >> v)) return false;
    e = static_cast<E>(v);
    return true;
}

}  // namespace

void writeUnits(std::ostream& out, const std::vector<Unit>& units) {
    out << units.size() << '\n';
    for (const Unit& u : units) {
        writeString(out, u.name);
        writeString(out, u.className);
        out << static_cast<int>(u.team) << ' ' << static_cast<int>(u.moveType) << ' ' << u.level << ' ' << u.exp << ' ';
        writeStats(out, u.stats);
        writeStats(out, u.growths);
        out << u.hp << ' ' << u.mov << ' ';
        const Weapon& w = u.weapon;
        writeString(out, w.name);
        out << static_cast<int>(w.type) << ' ' << w.might << ' ' << w.hit << ' ' << w.crit << ' ' << w.weight << ' '
            << w.minRange << ' ' << w.maxRange << ' ' << w.effective << ' ';
        out << u.x << ' ' << u.y << ' ' << u.done << ' ' << u.alive << ' ' << u.isLord << ' ' << u.isBoss << ' '
            << static_cast<int>(u.ai) << ' ' << u.carrying << ' ' << u.carriedBy << ' ';
        writeLines(out, u.recruitTalk);
        writeLines(out, u.bossTalk);
        out << '\n';
    }
}

bool readUnits(std::istream& in, std::vector<Unit>& units) {
    size_t n = 0;
    if (!(in >> n) || n > 1000) return false;
    units.assign(n, Unit{});
    for (Unit& u : units) {
        Weapon& w = u.weapon;
        bool ok = readString(in, u.name) && readString(in, u.className) && readEnum(in, u.team) &&
                  readEnum(in, u.moveType) && (in >> u.level >> u.exp) && readStats(in, u.stats) &&
                  readStats(in, u.growths) && (in >> u.hp >> u.mov) && readString(in, w.name) && readEnum(in, w.type) &&
                  (in >> w.might >> w.hit >> w.crit >> w.weight >> w.minRange >> w.maxRange >> w.effective) &&
                  (in >> u.x >> u.y >> u.done >> u.alive >> u.isLord >> u.isBoss) && readEnum(in, u.ai) &&
                  (in >> u.carrying >> u.carriedBy) && readLines(in, u.recruitTalk) && readLines(in, u.bossTalk);
        if (!ok) return false;
        u.drawX = static_cast<float>(u.x);
        u.drawY = static_cast<float>(u.y);
    }
    return true;
}
