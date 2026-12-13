#pragma once
#include "audio.h"
#include "combat.h"
#include "level.h"
#include <functional>
#include <map>
#include <random>
#include <string>
#include <vector>

constexpr int TILE = 48;
constexpr int MAP_W = 16, MAP_H = 11;
constexpr int PANEL_W = 272, BAR_H = 64;
constexpr int SCREEN_W = MAP_W * TILE + PANEL_W;
constexpr int SCREEN_H = MAP_H * TILE + BAR_H;
constexpr int STRIP_W = 136;  // the slim info strip of the phone layout

class Game {
public:
    // persist: resume from the save file if there is one, and keep it up to date while playing.
    Game(bool autoplay, int startChapter = 0, bool persist = false);
    ~Game();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    void update(float dt);
    void draw() const;

    // The run is over on defeat or after clearing the last chapter; earlier victories lead to the next chapter.
    bool over() const { return state == State::Defeat || (state == State::Victory && chapter + 1 == kChapterCount); }
    bool won() const { return state == State::Victory; }
    int turnNumber() const { return turn; }
    // Seconds into the current battle scene, or -1 when none is showing (used for debug screenshots).
    float battleClock() const { return sceneActive && state == State::Combat ? sceneT : -1; }
    // Width of the game's drawing area: the full screen, or just the map while the side panel is hidden.
    int viewWidth() const { return strip ? MAP_W * TILE + STRIP_W : panelHidden ? MAP_W * TILE : SCREEN_W; }
    int viewHeight() const { return strip ? MAP_H * TILE : SCREEN_H; }
    void hidePanel() { panelHidden = true; }
    // Phone layout: a slim strip beside the map instead of the panel and bottom bar, tap-oriented hints.
    // Tab (the Info button) then switches between the strip and the full desktop layout.
    void useTouchLayout() { touchUI = strip = true; }

private:
    enum class State { Banner, PlayerIdle, Selected, Moving, Menu, Target, Combat, LevelUp, AITurn, Victory, Defeat, Dialogue };
    enum class MenuKind { Action, Map };
    enum class ActionKind { Attack, Heal, Drop, Rescue, Talk };

    struct Reach {
        std::vector<int> cost, prev;  // cost -1 = unreachable
    };
    struct Input {
        int dx = 0, dy = 0;
        bool confirm = false, cancel = false, danger = false;
        int cycle = 0;  // +1 / -1: jump to the next / previous unit that can still act
        bool fast = false;          // confirm held: fast-forward battle scenes
        bool toggleScenes = false;  // turn battle scenes on/off
        bool togglePanel = false;   // show/hide the side panel
        bool mute = false;
        int pick = -1;              // number key 1-9: choose that menu item directly
        bool endTurn = false;       // P: end the player phase (opens the map menu first if anyone can still act)
        bool lord = false;          // L / Home: jump the cursor to Rowan
        bool help = false;          // H / F1: show or hide the controls overlay
        bool mouseMoved = false;
        bool click = false;          // left click / tap this frame
        int tapX = -1, tapY = -1;    // map tile under the click (-1 when it landed off the map)
        int mx = -1, my = -1;  // hovered map tile
        Vector2 mouse{};
    };
    struct Popup {
        std::string text;
        float x, y, t;
        Color color;
    };
    struct LevelUpInfo {
        int unit, level;
        Stats gains;
    };

    void newCampaign(int startChapter);
    void startChapter();  // (re)starts the current chapter with the army in `roster`
    void advanceChapter();
    void spawnReinforcements();  // enemies due this turn enter the map
    std::vector<Unit> survivors() const;  // the player's army as it carries into the next chapter

    // Saving: the battle is saved whenever control returns to the player; between chapters, only the army.
    void saveBattle() const;
    void saveChapterStart(int chapterIndex, const std::vector<Unit>& army) const;
    void writeSave(const std::string& text) const;
    bool resume();  // false if there's no usable save
    void onStateEntered();  // save at the right moments
    void loadSprites();

    // queries
    int idx(int x, int y) const { return y * map.w + x; }
    int unitAt(int x, int y) const;
    int lordIndex() const;
    bool teamAlive(Team t) const;
    bool isAIPhase() const { return phase == Team::Enemy || autoplay; }
    Reach computeReach(int ui, int maxCost) const;
    bool standable(int ui, const Reach& r, int tile) const;
    std::vector<int> pathTo(const Reach& r, int tile) const;
    void computeRanges(int ui, std::vector<char>& move, std::vector<char>& attack) const;
    std::vector<int> targetsFrom(int ui, int x, int y, ActionKind kind) const;
    Rectangle menuRect() const;
    int menuItemH() const { return touchUI ? 40 : 30; }  // taller rows for fingers
    int bestAttackTile(int ui, int target) const;
    int closestStandable(int ui, int x, int y) const;
    std::vector<int> dropTiles(int ui) const;
    float strikeImpact() const;  // seconds into a strike when damage lands
    float strikeLength() const;

    // flow
    void beginPhase(Team t);
    void afterAction();
    void selectUnit(int ui);
    void startMove(int ui, std::vector<int> movePath, bool byAI);
    void finishMove();
    void openActionMenu();
    void openMapMenu();
    void startCombat(int a, int d);
    void startHeal(int h, int t);
    void rescue(int carrier, int ally);
    void drop(int carrier, int tile);
    void beginStrike();  // sets up strikes[strikeIndex]: decides whether it opens with a cut-in
    void applyStrike(const Strike& s);
    void endCombat();
    int expFor(const Unit& u, const Unit& foe, bool landedHit, bool killed) const;
    void gainExp(int ui, int amount);
    void runAI(int ui);
    void addPopup(int x, int y, std::string text, Color c);
    void showLevelUp();
    // Shows `lines` one at a time (Z to advance), then runs `then`.
    void say(std::vector<Line> lines, std::function<void()> then);
    void recruit(int lord, int target);
    void visit(int ui);
    Village* villageAt(int x, int y);
    void addShake(float amount) { shake = std::max(shake, amount); }

    // per-state input handling
    Input readInput();
    void moveCursor(const Input& in);
    void updatePlayerIdle(const Input& in);
    void updateSelected(const Input& in);
    void updateMenu(const Input& in);
    void updateTarget(const Input& in);
    void updateCombat(float dt);
    void updateAI(float dt);

    // drawing
    void drawTile(int x, int y) const;
    void drawHighlights() const;
    void drawUnits() const;
    // battle: draw from the crisp (nearest-pixel) texture at the sprite's battle size.
    bool drawUnitSprite(int ui, Vector2 feet, float scale, bool faceLeft, Color tint, bool battle = false) const;
    void drawBattleScene() const;
    void drawCursor() const;
    void drawMenu() const;
    void drawCombatHud() const;
    void drawPanel(int px) const;
    void drawStrip(int px) const;
    void drawUnitInfo(const Unit& u, int x, int y) const;
    void drawForecast(int x, int y) const;
    void drawBottomBar() const;
    void drawLevelUp() const;
    void drawHelp() const;
    void drawDialogue() const;
    void drawCenterBanner(const char* text, Color c, const char* sub) const;
    void drawPhaseBanner() const;  // PLAYER / ENEMY PHASE: a slanted band that slashes across the map
    // Special-attack cut-in over the battle scene: a close-up of the striker and their battle cry.
    void drawCutIn(float ct, int striker, bool fromRight) const;

    struct Anim {
        int row, frames;
        int hit = -1;           // attack only: frame shown when damage lands; frames before it stretch to fit the wind-up
        std::vector<int> cols;  // atlas columns to play, in order; empty = 0..frames-1
    };
    struct Sprite {
        Texture2D tex;          // mipmapped and smoothed, for the small map sprites
        Texture2D battleTex;    // nearest-pixel, for the enlarged battle scene
        float battleScale = 1;  // extra size in battle scenes (mounted units stand taller than infantry)
        bool facesLeft;  // art drawn facing left; flipped so player units face right
        // Cell layout within tex, in texture pixels. A static sprite is one cell covering the whole texture.
        int cellW = 0, cellH = 0, anchorX = 0, feetY = 0;
        std::map<std::string, Anim> anims;  // idle, walk, attack, hurt, dodge, death (any may be missing)
        std::string png;  // source image, so recolored variants can be built from it
    };
    struct AnimPick {
        const char* name;
        float t;  // seconds since the animation started
    };
    AnimPick pickAnim(int ui) const;
    bool facingLeft(int ui) const;
    std::map<std::string, Sprite> sprites;  // keyed by className; classes without one draw as tokens

    // Battle-scene backdrops: parallax layers back to front, from assets/backgrounds/<name>/1.png, 2.png, ...
    std::map<std::string, std::vector<Texture2D>> backdrops;
    const std::vector<Texture2D>* backdropFor() const;  // nullptr: draw the plain sky and hills
    Texture2D fireball{};  // Fire/Elfire projectile: a strip of square-ish frames, flying right
    int fireballFrames = 0;
    void loadArt();

    Map map;
    std::vector<Unit> units;
    std::string objective, chapterName;
    int chapter = 0;
    std::vector<Unit> roster;  // surviving player army as of the start of the current chapter
    std::mt19937 rng;
    bool autoplay;
    bool persist = false;

    State state = State::Banner;
    Team phase = Team::Player;
    int turn = 0;
    int cursorX = 0, cursorY = 0;
    int active = -1;   // unit currently acting
    int inspect = -1;  // enemy whose range is being previewed
    int origX = 0, origY = 0;
    Reach reach;
    std::vector<char> moveMask, attackMask;
    std::vector<int> path;
    bool showDanger = false;
    bool showHelp = false;
    std::vector<Village> villages;  // this chapter's villages; visited or razed ones are removed
    std::vector<Reinforcement> reinforcements;  // enemies still to arrive this chapter
    int surviveTurns = 0;  // > 0: the chapter is also won by lasting this many turns
    bool rout = false;     // the boss alone isn't enough: every enemy must fall

    std::vector<Line> dialogue;
    size_t dialogueIndex = 0;
    float dialogueT = 0;  // seconds the current line has been showing (text types out)
    std::function<void()> afterDialogue;

    float shake = 0;  // screen shake strength, decays to zero

    std::vector<int> movePath;
    float moveT = 0;
    bool moveByAI = false;

    MenuKind menuKind = MenuKind::Action;
    std::vector<std::string> menu;
    int menuIndex = 0;
    ActionKind actionKind = ActionKind::Attack;
    std::vector<int> targets;
    int targetIndex = 0;

    int pendingAttack = -1;  // enemy to attack as soon as the current player move finishes
    bool battleScenes = true;  // show the GBA-style battle screen for attacks
    bool touchUI = false;      // phone build
    bool strip = false;        // phone layout (see useTouchLayout)
    bool panelHidden = false;  // side panel collapsed; the forecast then overlays the map while targeting
    bool sceneActive = false;  // the current combat is using it
    float sceneT = 0;          // seconds since the battle scene opened
    Forecast combatForecast{};
    float shownHp[2] = {0, 0};  // attacker/defender HP as drawn; eases toward the real value

    int combatA = -1, combatD = -1;
    bool combatIsHeal = false;
    std::vector<Strike> strikes;
    size_t strikeIndex = 0;
    float combatTimer = 0;
    bool strikeApplied = false;
    bool landed[2] = {false, false};
    bool cutIn = false;         // the current strike opens with a cut-in (crits, and killing blows on or by a boss)
    bool cutInSounded = false;

    std::vector<LevelUpInfo> levelUps;
    float levelTimer = 0;

    std::vector<int> aiQueue;
    float aiDelay = 0;
    int aiTarget = -1;
    ActionKind aiAction = ActionKind::Attack;

    std::vector<Popup> popups;
    std::string bannerText;
    float bannerTimer = 0;
    int padHeldX = 0, padHeldY = 0;  // gamepad direction currently held, for auto-repeat
    float padRepeat = 0;
    std::string message;

    Audio audio;
    State lastState = State::Banner;  // for the cursor tick
    int lastCursorX = -1, lastCursorY = -1, lastMenuIndex = -1;
};
