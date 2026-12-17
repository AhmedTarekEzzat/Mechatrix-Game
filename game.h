#pragma once
#include "grid.h"
#include "blocks.cpp"
#include "colors.h"
#include <vector>
#include <string>

enum GameMode
{
    MODE_CLASSIC = 0,
    MODE_SPRINT_40 = 1,
    MODE_ULTRA_2MIN = 2
};

struct PlayerScore
{
    std::string name;
    int score;
    int level;
    int lines;
    float timeSeconds;
    GameMode mode;
};

struct ScorePopup
{
    std::string text;
    float y;
    float timer;
    Color color;
};

class Game
{
public:
    Game();
    ~Game();
    void Draw(Font font);
    void Update();
    void HandleInput();
    void MoveBlockDown();
    void Reset();
    void ToggleMute();
    void UpdateAudioVolumes();
    void CycleTheme();
    void CycleGameMode(int dir);
    std::string GetModeName(GameMode m) const;
    std::string GetModeName() const;
    ThemePalette GetCurrentPalette() const;
    double GetFallInterval();
    void SaveScoreToLeaderboard();
    void ResetLeaderboard();
    void SaveSettings();
    void LoadSettings();
    void PlayMoveSound();
    bool IsInDanger() const;

    bool gameOver;
    bool modeCompleted;
    bool isPaused;
    bool isMuted;
    bool newHighScoreBeaten;
    float newHighScoreBannerTimer;

    int score;
    int level;
    int combo;
    int totalLinesCleared;
    float modeTimer;
    int highScore;
    std::string playerName;
    std::string highScorerName;
    std::vector<PlayerScore> leaderboard;

    float musicVolume;
    float sfxVolume;
    ThemeType currentTheme;
    GameMode currentMode;

    Music music;

private:
    void MoveBlockLeft();
    void MoveBlockRight();
    void RotateBlock();
    void HardDrop();
    void HoldCurrentBlock();
    Block GetRandomBlock();
    std::vector<Block> GetAllBlocks();
    bool IsBlockOutside();
    bool IsBlockOutside(Block& block);
    void LockBlock();
    void FinishLineClear();
    bool BlockFits();
    bool BlockFits(Block& block);
    void UpdateScore(int linesCleared, int moveDownPoints);
    void DrawGhostBlock();
    void LoadLeaderboard();
    void RefreshTopScoreForCurrentMode();
    void AddPopup(const std::string& text, Color color);
    void TriggerShake(float intensity, float duration);
    static std::string ToLowerStr(const std::string& s);

    Grid grid;
    std::vector<Block> blocks;
    Block currentBlock;
    Block nextBlock;
    Block holdBlock;
    bool hasHoldBlock;
    bool canHold;

    std::vector<int> flashingRows;
    float flashTimer;

    float lockDelayTimer;
    int lockMoveResets;

    float shakeTimer;
    float shakeIntensity;

    float leftHoldTimer;
    float rightHoldTimer;
    float downHoldTimer;
    std::vector<ScorePopup> popups;

    Sound rotateSound;
    Sound clearSound;
    Sound dropSound;
    Sound gameOverSound;
    Sound levelUpSound;
    Sound moveSound;
};