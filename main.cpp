#include <raylib.h>
#include "game.h"
#include "colors.h"
#include <iostream>
#include <string>
#include <algorithm>
#include <cstdio>

enum ScreenType
{
    SCREEN_INTRO,
    SCREEN_ENTER_NAME,
    SCREEN_PLAYING,
    SCREEN_LEADERBOARD,
    SCREEN_SETTINGS,
    SCREEN_CONTROLS,
    SCREEN_CREDITS
};

double lastUpdateTime = 0;

bool EventTriggered(double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}

class GameScreen
{
public:
    virtual void Update(Game& game, ScreenType& currentScreen, ScreenType& baseScreen, std::string& nameInput) = 0;
    virtual void Draw(Game& game, Font font, const std::string& nameInput) = 0;
    virtual ~GameScreen() {}
};

// 0. ECU++ GAMES Splash Intro Screen
class IntroScreen : public GameScreen
{
private:
    Texture2D logo;
    float timer = 0.0f;
    const float fadeInTime = 0.8f;
    const float holdTime = 1.6f;
    const float fadeOutTime = 0.8f;

public:
    IntroScreen()
    {
        logo = LoadTexture("intro.png");
        if (logo.id != 0)
        {
            SetTextureFilter(logo, TEXTURE_FILTER_BILINEAR);
        }
    }

    ~IntroScreen()
    {
        if (logo.id != 0)
        {
            UnloadTexture(logo);
        }
    }

    void Update(Game& game, ScreenType& currentScreen, ScreenType& baseScreen, std::string& nameInput) override
    {
        timer += GetFrameTime();
        float totalDuration = fadeInTime + holdTime + fadeOutTime;

        bool skipPressed = (logo.id == 0) ||
            IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE) ||
            IsKeyPressed(KEY_ESCAPE) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        if (timer >= totalDuration || skipPressed)
        {
            baseScreen = SCREEN_ENTER_NAME;
            currentScreen = SCREEN_ENTER_NAME;
            ResumeMusicStream(game.music);
        }
    }

    void Draw(Game& game, Font font, const std::string& nameInput) override
    {
        ClearBackground(BLACK);

        if (logo.id == 0) return;

        float totalDuration = fadeInTime + holdTime + fadeOutTime;
        float alpha = 1.0f;
        if (timer < fadeInTime)
        {
            alpha = timer / fadeInTime;
        }
        else if (timer > fadeInTime + holdTime)
        {
            float outElapsed = timer - (fadeInTime + holdTime);
            alpha = 1.0f - (outElapsed / fadeOutTime);
        }
        alpha = std::max(0.0f, std::min(1.0f, alpha));

        float zoom = 0.94f + 0.06f * std::min(1.0f, timer / totalDuration);
        float scale = (650.0f / (float)logo.width) * zoom;
        float drawW = logo.width * scale;
        float drawH = logo.height * scale;
        float drawX = (650.0f - drawW) / 2.0f;
        float drawY = (806.0f - drawH) / 2.0f;

        DrawTextureEx(logo, { drawX, drawY }, 0.0f, scale, Fade(WHITE, alpha));
    }
};

// 1. Name & Mode Entry Screen
class EnterNameScreen : public GameScreen
{
public:
    void Update(Game& game, ScreenType& currentScreen, ScreenType& baseScreen, std::string& nameInput) override
    {
        int key = GetCharPressed();
        while (key > 0)
        {
            if ((key >= 32) && (key <= 125) && (nameInput.length() < 12))
            {
                nameInput += (char)key;
            }
            key = GetCharPressed();
        }

        if (IsKeyPressed(KEY_BACKSPACE) && !nameInput.empty())
        {
            nameInput.pop_back();
        }

        if (IsKeyPressed(KEY_LEFT))
        {
            game.CycleGameMode(-1);
            game.PlayMoveSound();
        }
        else if (IsKeyPressed(KEY_RIGHT))
        {
            game.CycleGameMode(1);
            game.PlayMoveSound();
        }

        if (IsKeyPressed(KEY_ENTER) && !nameInput.empty())
        {
            game.playerName = nameInput;
            game.gameOver = false;
            game.Reset();
            game.PlayMoveSound();
            baseScreen = SCREEN_PLAYING;
            currentScreen = SCREEN_PLAYING;
            lastUpdateTime = GetTime();
            return;
        }
    }

    void Draw(Game& game, Font font, const std::string& nameInput) override
    {
        ThemePalette pal = game.GetCurrentPalette();
        ClearBackground(pal.bg);

        const char* title = "MECHATRIX";
        Vector2 titleSize = MeasureTextEx(font, title, 72, 2);
        DrawTextEx(font, title, { (650.0f - titleSize.x) / 2.0f, 80.0f }, 72, 2, YELLOW);

        // Mode Selector
        std::string modeLabel = "< MODE: " + game.GetModeName() + " >";
        Vector2 modeSize = MeasureTextEx(font, modeLabel.c_str(), 30, 2);
        DrawTextEx(font, modeLabel.c_str(), { (650.0f - modeSize.x) / 2.0f, 175.0f }, 30, 2, pal.accent);

        const char* prompt = "Enter Your Name:";
        Vector2 promptSize = MeasureTextEx(font, prompt, 38, 2);
        DrawTextEx(font, prompt, { (650.0f - promptSize.x) / 2.0f, 235.0f }, 38, 2, WHITE);

        DrawRectangleRounded({ 145.0f, 290.0f, 360.0f, 72.0f }, 0.3f, 6, pal.panel);

        std::string displayInput = nameInput + "_";
        Vector2 inputSize = MeasureTextEx(font, displayInput.c_str(), 44, 2);
        DrawTextEx(font, displayInput.c_str(), { (650.0f - inputSize.x) / 2.0f, 303.0f }, 44, 2, WHITE);

        const char* startHint = "Press ENTER to Start";
        Vector2 hintSize = MeasureTextEx(font, startHint, 32, 2);
        DrawTextEx(font, startHint, { (650.0f - hintSize.x) / 2.0f, 400.0f }, 32, 2, green);

        const char* lbHint = "Press TAB for Leader Board";
        Vector2 lbHintSize = MeasureTextEx(font, lbHint, 28, 2);
        DrawTextEx(font, lbHint, { (650.0f - lbHintSize.x) / 2.0f, 455.0f }, 28, 2, pal.accent);

        const char* subMenuHint = "[F1] Controls  |  [F2] Settings  |  [F3] Credits";
        Vector2 subSize = MeasureTextEx(font, subMenuHint, 20, 1);
        DrawTextEx(font, subMenuHint, { (650.0f - subSize.x) / 2.0f, 515.0f }, 20, 1, LIGHTGRAY);

        if (game.highScore > 0)
        {
            char bestBuf[64];
            if (game.currentMode == MODE_SPRINT_40)
                sprintf_s(bestBuf, "Top (%s): %s (%.1fs)", game.GetModeName().c_str(), game.highScorerName.c_str(), game.highScore / 10.0f);
            else
                sprintf_s(bestBuf, "Top (%s): %s (%d)", game.GetModeName().c_str(), game.highScorerName.c_str(), game.highScore);

            Vector2 bestSize = MeasureTextEx(font, bestBuf, 26, 2);
            DrawTextEx(font, bestBuf, { (650.0f - bestSize.x) / 2.0f, 600.0f }, 26, 2, orange);
        }
    }
};

// 2. Leaderboard Screen (Per-Mode Tabs + Level & Lines)
class LeaderboardScreen : public GameScreen
{
private:
    GameMode viewMode = MODE_CLASSIC;
    bool initialized = false;

public:
    void ResetInit() { initialized = false; }

    void Update(Game& game, ScreenType& currentScreen, ScreenType& baseScreen, std::string& nameInput) override
    {
        if (!initialized)
        {
            viewMode = game.currentMode;
            initialized = true;
        }

        if (IsKeyPressed(KEY_LEFT))
        {
            viewMode = (GameMode)(((int)viewMode + 2) % 3);
            game.PlayMoveSound();
        }
        else if (IsKeyPressed(KEY_RIGHT))
        {
            viewMode = (GameMode)(((int)viewMode + 1) % 3);
            game.PlayMoveSound();
        }
    }

    void Draw(Game& game, Font font, const std::string& nameInput) override
    {
        ThemePalette pal = game.GetCurrentPalette();
        ClearBackground(pal.bg);

        const char* lbTitle = "LEADER BOARD";
        Vector2 lbTitleSize = MeasureTextEx(font, lbTitle, 50, 2);
        DrawTextEx(font, lbTitle, { (650.0f - lbTitleSize.x) / 2.0f, 35.0f }, 50, 2, YELLOW);

        std::string modeTab = "< " + game.GetModeName(viewMode) + " >";
        Vector2 tabSize = MeasureTextEx(font, modeTab.c_str(), 28, 2);
        DrawTextEx(font, modeTab.c_str(), { (650.0f - tabSize.x) / 2.0f, 92.0f }, 28, 2, pal.accent);

        DrawRectangleRounded({ 45.0f, 135.0f, 560.0f, 555.0f }, 0.1f, 6, pal.panel);

        // Table Header
        DrawTextEx(font, "PLAYER", { 70.0f, 148.0f }, 22, 1, LIGHTGRAY);
        DrawTextEx(font, "LVL", { 340.0f, 148.0f }, 22, 1, LIGHTGRAY);
        DrawTextEx(font, "LINES", { 405.0f, 148.0f }, 22, 1, LIGHTGRAY);
        DrawTextEx(font, viewMode == MODE_SPRINT_40 ? "TIME" : "SCORE", { 505.0f, 148.0f }, 22, 1, LIGHTGRAY);

        std::vector<PlayerScore> filtered;
        for (const auto& entry : game.leaderboard)
        {
            if (entry.mode == viewMode) filtered.push_back(entry);
        }

        if (filtered.empty())
        {
            const char* emptyMsg = "No records for this mode yet!";
            Vector2 emptySize = MeasureTextEx(font, emptyMsg, 30, 2);
            DrawTextEx(font, emptyMsg, { (650.0f - emptySize.x) / 2.0f, 390.0f }, 30, 2, WHITE);
        }
        else
        {
            int maxRows = std::min(10, (int)filtered.size());
            for (int i = 0; i < maxRows; i++)
            {
                float yPos = 185.0f + i * 49.0f;
                Color rowColor = WHITE;
                if (i == 0) rowColor = YELLOW;
                else if (i == 1) rowColor = cyan;
                else if (i == 2) rowColor = orange;

                std::string rankAndName = std::to_string(i + 1) + ". " + filtered[i].name;
                DrawTextEx(font, rankAndName.c_str(), { 70.0f, yPos }, 28, 2, rowColor);
                DrawTextEx(font, std::to_string(filtered[i].level).c_str(), { 348.0f, yPos }, 28, 2, WHITE);
                DrawTextEx(font, std::to_string(filtered[i].lines).c_str(), { 418.0f, yPos }, 28, 2, WHITE);

                char valBuf[24];
                if (viewMode == MODE_SPRINT_40)
                    sprintf_s(valBuf, "%.1fs", filtered[i].timeSeconds);
                else
                    sprintf_s(valBuf, "%d", filtered[i].score);

                Vector2 valSize = MeasureTextEx(font, valBuf, 28, 2);
                DrawTextEx(font, valBuf, { 585.0f - valSize.x, yPos }, 28, 2, green);
            }
        }

        const char* backHint = "LEFT/RIGHT: Mode   |   Press L or TAB to Return";
        Vector2 backSize = MeasureTextEx(font, backHint, 23, 1);
        DrawTextEx(font, backHint, { (650.0f - backSize.x) / 2.0f, 725.0f }, 23, 1, WHITE);
    }
};

// 3. Settings, Themes & Data Reset Screen
class SettingsScreen : public GameScreen
{
private:
    int selectedOption = 0; // 0: Music, 1: SFX, 2: Theme, 3: Reset Leaderboard
    bool resetConfirmed = false;

public:
    void ResetState()
    {
        resetConfirmed = false;
    }

    void Update(Game& game, ScreenType& currentScreen, ScreenType& baseScreen, std::string& nameInput) override
    {
        if (IsKeyPressed(KEY_UP))
        {
            selectedOption = (selectedOption + 3) % 4;
            resetConfirmed = false;
            game.PlayMoveSound();
        }
        else if (IsKeyPressed(KEY_DOWN))
        {
            selectedOption = (selectedOption + 1) % 4;
            resetConfirmed = false;
            game.PlayMoveSound();
        }

        if (IsKeyPressed(KEY_LEFT))
        {
            if (selectedOption == 0) { game.musicVolume = std::max(0.0f, game.musicVolume - 0.1f); game.SaveSettings(); }
            else if (selectedOption == 1) { game.sfxVolume = std::max(0.0f, game.sfxVolume - 0.1f); game.SaveSettings(); }
            else if (selectedOption == 2) game.CycleTheme();
            game.UpdateAudioVolumes();
            game.PlayMoveSound();
        }
        else if (IsKeyPressed(KEY_RIGHT))
        {
            if (selectedOption == 0) { game.musicVolume = std::min(1.0f, game.musicVolume + 0.1f); game.SaveSettings(); }
            else if (selectedOption == 1) { game.sfxVolume = std::min(1.0f, game.sfxVolume + 0.1f); game.SaveSettings(); }
            else if (selectedOption == 2) game.CycleTheme();
            else if (selectedOption == 3 && !resetConfirmed)
            {
                game.ResetLeaderboard();
                resetConfirmed = true;
            }
            game.UpdateAudioVolumes();
            game.PlayMoveSound();
        }

        if (IsKeyPressed(KEY_ENTER))
        {
            if (selectedOption == 3 && !resetConfirmed)
            {
                game.ResetLeaderboard();
                resetConfirmed = true;
                game.PlayMoveSound();
            }
            else
            {
                game.PlayMoveSound();
                currentScreen = baseScreen;
                lastUpdateTime = GetTime();
            }
        }
    }

    void Draw(Game& game, Font font, const std::string& nameInput) override
    {
        ThemePalette pal = game.GetCurrentPalette();
        ClearBackground(pal.bg);

        const char* title = "SETTINGS & THEMES";
        Vector2 titleSize = MeasureTextEx(font, title, 48, 2);
        DrawTextEx(font, title, { (650.0f - titleSize.x) / 2.0f, 65.0f }, 48, 2, YELLOW);

        DrawRectangleRounded({ 55.0f, 150.0f, 540.0f, 490.0f }, 0.12f, 6, pal.panel);

        // Option 0: Music Volume
        Color c0 = (selectedOption == 0) ? YELLOW : WHITE;
        char musBuf[32];
        sprintf_s(musBuf, "Music Volume: < %d%% >", (int)(game.musicVolume * 100.0f + 0.5f));
        DrawTextEx(font, musBuf, { 95.0f, 195.0f }, 32, 2, c0);
        DrawRectangle(95, 238, 460, 16, pal.gridEmpty);
        DrawRectangle(95, 238, (int)(460 * game.musicVolume), 16, green);

        // Option 1: SFX Volume
        Color c1 = (selectedOption == 1) ? YELLOW : WHITE;
        char sfxBuf[32];
        sprintf_s(sfxBuf, "SFX Volume:   < %d%% >", (int)(game.sfxVolume * 100.0f + 0.5f));
        DrawTextEx(font, sfxBuf, { 95.0f, 295.0f }, 32, 2, c1);
        DrawRectangle(95, 338, 460, 16, pal.gridEmpty);
        DrawRectangle(95, 338, (int)(460 * game.sfxVolume), 16, cyan);

        // Option 2: Theme
        Color c2 = (selectedOption == 2) ? YELLOW : WHITE;
        std::string themeBuf = "Visual Theme: < " + pal.name + " >";
        DrawTextEx(font, themeBuf.c_str(), { 95.0f, 405.0f }, 32, 2, c2);

        // Option 3: Reset Leaderboard
        Color c3 = (selectedOption == 3) ? YELLOW : WHITE;
        const char* resetLabel = resetConfirmed ? "Leaderboard Cleared!" : "Reset Leaderboard: [ENTER]";
        DrawTextEx(font, resetLabel, { 95.0f, 505.0f }, 30, 2, resetConfirmed ? green : c3);

        const char* hint = "UP/DOWN: Select | LEFT/RIGHT: Adjust | F2/ENTER: Back";
        Vector2 hintSize = MeasureTextEx(font, hint, 20, 1);
        DrawTextEx(font, hint, { (650.0f - hintSize.x) / 2.0f, 685.0f }, 20, 1, WHITE);
    }
};

// 4. Controls / How to Play Screen
class ControlsScreen : public GameScreen
{
public:
    void Update(Game& game, ScreenType& currentScreen, ScreenType& baseScreen, std::string& nameInput) override
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            game.PlayMoveSound();
            currentScreen = baseScreen;
            lastUpdateTime = GetTime();
        }
    }

    void Draw(Game& game, Font font, const std::string& nameInput) override
    {
        ThemePalette pal = game.GetCurrentPalette();
        ClearBackground(pal.bg);

        const char* title = "HOW TO PLAY";
        Vector2 titleSize = MeasureTextEx(font, title, 50, 2);
        DrawTextEx(font, title, { (650.0f - titleSize.x) / 2.0f, 55.0f }, 50, 2, YELLOW);

        DrawRectangleRounded({ 45.0f, 135.0f, 560.0f, 530.0f }, 0.1f, 6, pal.panel);

        const char* controlsList[][2] = {
            { "LEFT / RIGHT", "Move Piece" },
            { "DOWN", "Soft Drop (+1 pt)" },
            { "UP / SPACE", "Rotate Piece" },
            { "ENTER", "Hard Drop (+2 pts/row)" },
            { "C / SHIFT", "Hold / Swap Piece" },
            { "P", "Pause / Resume" },
            { "M", "Mute / Unmute All" },
            { "L / TAB", "Leader Board" },
            { "F1 / F2 / F3", "Help / Settings / Credits" }
        };

        for (int i = 0; i < 9; i++)
        {
            float y = 165.0f + i * 52.0f;
            DrawTextEx(font, controlsList[i][0], { 72.0f, y }, 23, 1, pal.accent);
            DrawTextEx(font, controlsList[i][1], { 275.0f, y }, 23, 1, WHITE);
        }

        const char* backHint = "Press F1 or ENTER to Return";
        Vector2 backSize = MeasureTextEx(font, backHint, 28, 2);
        DrawTextEx(font, backHint, { (650.0f - backSize.x) / 2.0f, 710.0f }, 28, 2, green);
    }
};

// 5. Credits / About Screen
class CreditsScreen : public GameScreen
{
public:
    void Update(Game& game, ScreenType& currentScreen, ScreenType& baseScreen, std::string& nameInput) override
    {
        if (IsKeyPressed(KEY_ENTER))
        {
            game.PlayMoveSound();
            currentScreen = baseScreen;
            lastUpdateTime = GetTime();
        }
    }

    void Draw(Game& game, Font font, const std::string& nameInput) override
    {
        ThemePalette pal = game.GetCurrentPalette();
        ClearBackground(pal.bg);

        const char* title = "MECHATRIX";
        Vector2 titleSize = MeasureTextEx(font, title, 64, 2);
        DrawTextEx(font, title, { (650.0f - titleSize.x) / 2.0f, 65.0f }, 64, 2, YELLOW);

        const char* sub = "Advanced Programming Project (Group G1-2)";
        Vector2 subSize = MeasureTextEx(font, sub, 23, 1);
        DrawTextEx(font, sub, { (650.0f - subSize.x) / 2.0f, 140.0f }, 23, 1, pal.accent);

        DrawRectangleRounded({ 65.0f, 185.0f, 520.0f, 455.0f }, 0.1f, 6, pal.panel);

        const char* teamHeader = "DEVELOPED BY";
        Vector2 thSize = MeasureTextEx(font, teamHeader, 30, 2);
        DrawTextEx(font, teamHeader, { (650.0f - thSize.x) / 2.0f, 215.0f }, 30, 2, orange);

        const char* members[] = {
            "Ahmed Tarek",
            "Ahmed Hassan",
            "Alaa Hussein"
        };

        for (int i = 0; i < 3; i++)
        {
            Vector2 mSize = MeasureTextEx(font, members[i], 32, 2);
            DrawTextEx(font, members[i], { (650.0f - mSize.x) / 2.0f, 275.0f + i * 52.0f }, 32, 2, WHITE);
        }

        const char* uni = "Egyptian Chinese University (ECU)";
        Vector2 uniSize = MeasureTextEx(font, uni, 24, 1);
        DrawTextEx(font, uni, { (650.0f - uniSize.x) / 2.0f, 475.0f }, 24, 1, cyan);

        const char* tech = "Built with C++17 & raylib";
        Vector2 techSize = MeasureTextEx(font, tech, 24, 1);
        DrawTextEx(font, tech, { (650.0f - techSize.x) / 2.0f, 525.0f }, 24, 1, LIGHTGRAY);

        const char* backHint = "Press F3 or ENTER to Return";
        Vector2 backSize = MeasureTextEx(font, backHint, 28, 2);
        DrawTextEx(font, backHint, { (650.0f - backSize.x) / 2.0f, 700.0f }, 28, 2, green);
    }
};

// 6. Playing Screen
class PlayingScreen : public GameScreen
{
public:
    void Update(Game& game, ScreenType& currentScreen, ScreenType& baseScreen, std::string& nameInput) override
    {
        if (IsKeyPressed(KEY_N))
        {
            game.PlayMoveSound();
            game.SaveScoreToLeaderboard();
            nameInput = "";
            baseScreen = SCREEN_ENTER_NAME;
            currentScreen = SCREEN_ENTER_NAME;
            return;
        }

        game.HandleInput();
        game.Update();

        if (!game.isPaused && EventTriggered(game.GetFallInterval()))
        {
            game.MoveBlockDown();
        }
    }

    void Draw(Game& game, Font font, const std::string& nameInput) override
    {
        ThemePalette pal = game.GetCurrentPalette();
        ClearBackground(pal.bg);

        // Current Player Name
        std::string playerLabel = "Player: " + game.playerName;
        Vector2 playerSize = MeasureTextEx(font, playerLabel.c_str(), 24, 2);
        DrawTextEx(font, playerLabel.c_str(), { 416.0f + (220.0f - playerSize.x) / 2.0f, 10.0f }, 24, 2, pal.accent);

        // Score Section
        DrawTextEx(font, "Score", { 482.0f, 40.0f }, 30, 2, WHITE);
        DrawRectangleRounded({ 416.0f, 72.0f, 220.0f, 50.0f }, 0.3f, 6, pal.panel);

        char scoreText[16];
        sprintf_s(scoreText, "%d", game.score);
        Vector2 textSize = MeasureTextEx(font, scoreText, 34, 2);
        DrawTextEx(font, scoreText, { 416.0f + (220.0f - textSize.x) / 2.0f, 80.0f }, 34, 2, WHITE);

        // Mode-Specific Box
        const char* box2Title = "Level";
        char box2Val[24];
        if (game.currentMode == MODE_SPRINT_40)
        {
            box2Title = "Lines (40)";
            sprintf_s(box2Val, "%d / 40", game.totalLinesCleared);
        }
        else if (game.currentMode == MODE_ULTRA_2MIN)
        {
            box2Title = "Time Left";
            sprintf_s(box2Val, "%.1fs", game.modeTimer);
        }
        else
        {
            sprintf_s(box2Val, "%d", game.level);
        }

        Vector2 b2TitleSize = MeasureTextEx(font, box2Title, 28, 2);
        DrawTextEx(font, box2Title, { 416.0f + (220.0f - b2TitleSize.x) / 2.0f, 136.0f }, 28, 2, WHITE);
        DrawRectangleRounded({ 416.0f, 168.0f, 220.0f, 48.0f }, 0.3f, 6, pal.panel);

        Vector2 levelSize = MeasureTextEx(font, box2Val, 32, 2);
        DrawTextEx(font, box2Val, { 416.0f + (220.0f - levelSize.x) / 2.0f, 176.0f }, 32, 2, YELLOW);

        // Next & Hold Side-by-Side Boxes
        DrawTextEx(font, "Next", { 442.0f, 228.0f }, 28, 2, WHITE);
        DrawRectangleRounded({ 416.0f, 260.0f, 105.0f, 115.0f }, 0.25f, 6, pal.panel);

        DrawTextEx(font, "Hold", { 558.0f, 228.0f }, 28, 2, WHITE);
        DrawRectangleRounded({ 531.0f, 260.0f, 105.0f, 115.0f }, 0.25f, 6, pal.panel);

        // High Score / Best Time Section
        DrawTextEx(font, game.currentMode == MODE_SPRINT_40 ? "Best Time" : "Best Score", { 448.0f, 388.0f }, 28, 2, YELLOW);
        DrawRectangleRounded({ 416.0f, 420.0f, 220.0f, 82.0f }, 0.3f, 6, pal.panel);

        Vector2 hsNameSize = MeasureTextEx(font, game.highScorerName.c_str(), 24, 2);
        DrawTextEx(font, game.highScorerName.c_str(), { 416.0f + (220.0f - hsNameSize.x) / 2.0f, 430.0f }, 24, 2, WHITE);

        char hsText[24];
        if (game.currentMode == MODE_SPRINT_40 && game.highScore > 0)
            sprintf_s(hsText, "%.1fs", game.highScore / 10.0f);
        else
            sprintf_s(hsText, "%d", game.highScore);

        Vector2 hsSize = MeasureTextEx(font, hsText, 30, 2);
        DrawTextEx(font, hsText, { 416.0f + (220.0f - hsSize.x) / 2.0f, 462.0f }, 30, 2, green);

        // Controls Shortcuts
        DrawTextEx(font, "[C/Shift] Hold [ENTER] Drop", { 416.0f, 518.0f }, 15, 1, LIGHTGRAY);
        DrawTextEx(font, "[P] Pause   [L/TAB] Ranks", { 416.0f, 540.0f }, 16, 1, LIGHTGRAY);
        DrawTextEx(font, "[F1] Help   [F2] Settings", { 416.0f, 562.0f }, 16, 1, LIGHTGRAY);
        DrawTextEx(font, "[N] Player", { 416.0f, 584.0f }, 16, 1, LIGHTGRAY);
        DrawTextEx(font, "[M] Mute", { 535.0f, 584.0f }, 16, 1, game.isMuted ? red : LIGHTGRAY);

        game.Draw(font);

        // Pause Overlay on Grid
        if (game.isPaused && !game.gameOver)
        {
            DrawRectangle(14, 14, 390, 780, Fade(BLACK, 0.65f));
            const char* pauseText = "PAUSED";
            Vector2 pauseSize = MeasureTextEx(font, pauseText, 54, 2);
            DrawTextEx(font, pauseText, { 14.0f + (390.0f - pauseSize.x) / 2.0f, 360.0f }, 54, 2, YELLOW);

            const char* resumeText = "Press P to Resume";
            Vector2 resumeSize = MeasureTextEx(font, resumeText, 26, 2);
            DrawTextEx(font, resumeText, { 14.0f + (390.0f - resumeSize.x) / 2.0f, 425.0f }, 26, 2, WHITE);
        }

        // Game Over / Mode Complete Message
        if (game.gameOver)
        {
            const char* endTitle = game.modeCompleted ? "COMPLETED!" : "GAME OVER";
            Color endColor = game.modeCompleted ? green : red;
            DrawTextEx(font, endTitle, { 418.0f, 636.0f }, 38, 2, endColor);
            DrawTextEx(font, "Any key: Retry", { 418.0f, 686.0f }, 19, 1, WHITE);
            DrawTextEx(font, "[L/TAB] Leader Board", { 418.0f, 712.0f }, 19, 1, pal.accent);
            DrawTextEx(font, "[N] New Player", { 418.0f, 738.0f }, 19, 1, orange);
        }
    }
};

int main()
{
    InitWindow(650, 806, "Mechatrix");

    Image icon = LoadImage("icon.png");
    if (icon.data != nullptr)
    {
        SetWindowIcon(icon);
        UnloadImage(icon);
    }

    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    Font font = LoadFontEx("Font/monogram.ttf", 64, 0, 0);

    Game game;
    PauseMusicStream(game.music);

    IntroScreen introScreen;
    EnterNameScreen enterNameScreen;
    PlayingScreen playingScreen;
    LeaderboardScreen leaderboardScreen;
    SettingsScreen settingsScreen;
    ControlsScreen controlsScreen;
    CreditsScreen creditsScreen;

    ScreenType currentScreen = SCREEN_INTRO;
    ScreenType baseScreen = SCREEN_INTRO;
    std::string nameInput = "";

    while (WindowShouldClose() == false)
    {
        UpdateMusicStream(game.music);

        bool screenSwitchedThisFrame = false;

        if (currentScreen != SCREEN_INTRO)
        {
            // Global F1 (Controls) Toggle
            if (IsKeyPressed(KEY_F1))
            {
                game.PlayMoveSound();
                if (currentScreen != SCREEN_CONTROLS)
                {
                    if (currentScreen == SCREEN_PLAYING && !game.gameOver) game.isPaused = true;
                    currentScreen = SCREEN_CONTROLS;
                }
                else
                {
                    currentScreen = baseScreen;
                    lastUpdateTime = GetTime();
                }
                screenSwitchedThisFrame = true;
            }
            // Global F2 (Settings) Toggle
            else if (IsKeyPressed(KEY_F2))
            {
                game.PlayMoveSound();
                if (currentScreen != SCREEN_SETTINGS)
                {
                    if (currentScreen == SCREEN_PLAYING && !game.gameOver) game.isPaused = true;
                    settingsScreen.ResetState();
                    currentScreen = SCREEN_SETTINGS;
                }
                else
                {
                    currentScreen = baseScreen;
                    lastUpdateTime = GetTime();
                }
                screenSwitchedThisFrame = true;
            }
            // Global F3 (Credits) Toggle
            else if (IsKeyPressed(KEY_F3))
            {
                game.PlayMoveSound();
                if (currentScreen != SCREEN_CREDITS)
                {
                    if (currentScreen == SCREEN_PLAYING && !game.gameOver) game.isPaused = true;
                    currentScreen = SCREEN_CREDITS;
                }
                else
                {
                    currentScreen = baseScreen;
                    lastUpdateTime = GetTime();
                }
                screenSwitchedThisFrame = true;
            }
            // Global TAB or L (Leaderboard) Toggle
            else if (IsKeyPressed(KEY_TAB) || (IsKeyPressed(KEY_L) && currentScreen != SCREEN_ENTER_NAME))
            {
                game.PlayMoveSound();
                if (currentScreen != SCREEN_LEADERBOARD)
                {
                    if (currentScreen == SCREEN_PLAYING)
                    {
                        game.SaveScoreToLeaderboard();
                        if (!game.gameOver) game.isPaused = true;
                    }
                    leaderboardScreen.ResetInit();
                    currentScreen = SCREEN_LEADERBOARD;
                }
                else
                {
                    currentScreen = baseScreen;
                    lastUpdateTime = GetTime();
                }
                screenSwitchedThisFrame = true;
            }
        }

        GameScreen* activeScreen = &enterNameScreen;
        if (currentScreen == SCREEN_INTRO) activeScreen = &introScreen;
        else if (currentScreen == SCREEN_PLAYING) activeScreen = &playingScreen;
        else if (currentScreen == SCREEN_LEADERBOARD) activeScreen = &leaderboardScreen;
        else if (currentScreen == SCREEN_SETTINGS) activeScreen = &settingsScreen;
        else if (currentScreen == SCREEN_CONTROLS) activeScreen = &controlsScreen;
        else if (currentScreen == SCREEN_CREDITS) activeScreen = &creditsScreen;

        if (!screenSwitchedThisFrame)
        {
            activeScreen->Update(game, currentScreen, baseScreen, nameInput);
        }

        BeginDrawing();
        activeScreen->Draw(game, font, nameInput);
        EndDrawing();
    }

    UnloadFont(font);
    CloseWindow();
    return 0;
}