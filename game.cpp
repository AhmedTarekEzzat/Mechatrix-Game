#include "game.h"
#include <random>
#include <fstream>
#include <ctime>
#include <algorithm>
#include <cstdio>
#include <cctype>
#include <cmath>

Game::Game()
{
    srand((unsigned int)time(0));
    grid = Grid();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    hasHoldBlock = false;
    canHold = true;
    gameOver = false;
    modeCompleted = false;
    isPaused = false;
    isMuted = false;
    newHighScoreBeaten = false;
    newHighScoreBannerTimer = 0.0f;

    score = 0;
    level = 1;
    combo = -1;
    totalLinesCleared = 0;
    modeTimer = 0.0f;
    highScore = 0;
    playerName = "";
    highScorerName = "None";

    musicVolume = 0.7f;
    sfxVolume = 0.9f;
    currentTheme = THEME_CLASSIC;
    currentMode = MODE_CLASSIC;

    flashTimer = 0.0f;
    lockDelayTimer = 0.0f;
    lockMoveResets = 0;
    shakeTimer = 0.0f;
    shakeIntensity = 0.0f;

    leftHoldTimer = 0.0f;
    rightHoldTimer = 0.0f;
    downHoldTimer = 0.0f;

    LoadSettings();
    LoadLeaderboard();

    InitAudioDevice();
    music = LoadMusicStream("Sounds/music.mp3");
    PlayMusicStream(music);
    rotateSound = LoadSound("Sounds/rotate.mp3");
    clearSound = LoadSound("Sounds/clear.mp3");
    dropSound = LoadSound("Sounds/drop.wav");
    gameOverSound = LoadSound("Sounds/gameover.wav");
    levelUpSound = LoadSound("Sounds/levelup.wav");
    moveSound = LoadSound("Sounds/move.wav");
    UpdateAudioVolumes();
}

Game::~Game()
{
    UnloadSound(rotateSound);
    UnloadSound(clearSound);
    UnloadSound(dropSound);
    UnloadSound(gameOverSound);
    UnloadSound(levelUpSound);
    UnloadSound(moveSound);
    UnloadMusicStream(music);
    CloseAudioDevice();
}

std::string Game::ToLowerStr(const std::string& s)
{
    std::string out = s;
    for (char& c : out)
    {
        c = (char)std::tolower((unsigned char)c);
    }
    return out;
}

void Game::SaveSettings()
{
    std::ofstream outFile("settings.txt");
    if (outFile.is_open())
    {
        outFile << musicVolume << " " << sfxVolume << " " << (int)currentTheme << "\n";
        outFile.close();
    }
}

void Game::LoadSettings()
{
    std::ifstream inFile("settings.txt");
    if (inFile.is_open())
    {
        int themeInt = 0;
        if (inFile >> musicVolume >> sfxVolume >> themeInt)
        {
            musicVolume = std::max(0.0f, std::min(1.0f, musicVolume));
            sfxVolume = std::max(0.0f, std::min(1.0f, sfxVolume));
            if (themeInt >= 0 && themeInt <= 2)
            {
                currentTheme = (ThemeType)themeInt;
            }
        }
        inFile.close();
    }
}

void Game::ResetLeaderboard()
{
    leaderboard.clear();
    std::ofstream outFile("leaderboard.txt", std::ios::trunc);
    if (outFile.is_open()) outFile.close();
    RefreshTopScoreForCurrentMode();
}

void Game::UpdateAudioVolumes()
{
    float effectiveMusic = isMuted ? 0.0f : musicVolume;
    float effectiveSfx = isMuted ? 0.0f : sfxVolume;

    SetMusicVolume(music, effectiveMusic);
    SetSoundVolume(rotateSound, effectiveSfx);
    SetSoundVolume(clearSound, effectiveSfx);
    SetSoundVolume(dropSound, effectiveSfx);
    SetSoundVolume(gameOverSound, effectiveSfx);
    SetSoundVolume(levelUpSound, effectiveSfx);
    SetSoundVolume(moveSound, effectiveSfx * 0.45f);
}

void Game::ToggleMute()
{
    isMuted = !isMuted;
    UpdateAudioVolumes();
}

void Game::CycleTheme()
{
    currentTheme = (ThemeType)(((int)currentTheme + 1) % 3);
    SaveSettings();
}

void Game::CycleGameMode(int dir)
{
    int m = ((int)currentMode + dir + 3) % 3;
    currentMode = (GameMode)m;
    RefreshTopScoreForCurrentMode();
}

std::string Game::GetModeName(GameMode m) const
{
    if (m == MODE_SPRINT_40) return "SPRINT (40L)";
    if (m == MODE_ULTRA_2MIN) return "ULTRA (2 MIN)";
    return "CLASSIC";
}

std::string Game::GetModeName() const
{
    return GetModeName(currentMode);
}

ThemePalette Game::GetCurrentPalette() const
{
    return GetThemePalette(currentTheme);
}

void Game::PlayMoveSound()
{
    PlaySound(moveSound);
}

void Game::AddPopup(const std::string& text, Color color)
{
    popups.push_back({ text, 340.0f, 1.1f, color });
}

void Game::TriggerShake(float intensity, float duration)
{
    shakeIntensity = intensity;
    shakeTimer = duration;
}

bool Game::IsInDanger() const
{
    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 10; col++)
        {
            if (grid.grid[row][col] != 0) return true;
        }
    }
    return false;
}

void Game::RefreshTopScoreForCurrentMode()
{
    highScore = 0;
    highScorerName = "None";
    for (const auto& entry : leaderboard)
    {
        if (entry.mode == currentMode)
        {
            highScore = (currentMode == MODE_SPRINT_40) ? (int)(entry.timeSeconds * 10.0f + 0.5f) : entry.score;
            highScorerName = entry.name;
            break;
        }
    }
}

void Game::LoadLeaderboard()
{
    leaderboard.clear();
    std::ifstream inFile("leaderboard.txt");
    if (inFile.is_open())
    {
        int modeInt, s, lvl, lns;
        float tSec;
        std::string n;
        while (inFile >> modeInt >> s >> lvl >> lns >> tSec)
        {
            inFile.ignore();
            std::getline(inFile, n);
            if (!n.empty())
            {
                leaderboard.push_back({ n, s, lvl, lns, tSec, (GameMode)modeInt });
            }
        }
        inFile.close();
    }

    std::sort(leaderboard.begin(), leaderboard.end(), [](const PlayerScore& a, const PlayerScore& b) {
        if (a.mode != b.mode) return a.mode < b.mode;
        if (a.mode == MODE_SPRINT_40) return a.timeSeconds < b.timeSeconds;
        return a.score > b.score;
        });

    RefreshTopScoreForCurrentMode();
}

void Game::SaveScoreToLeaderboard()
{
    if (currentMode == MODE_SPRINT_40)
    {
        if (!modeCompleted) return;
    }
    else
    {
        if (score <= 0) return;
    }

    std::string activeName = playerName.empty() ? "Player" : playerName;
    std::string activeLower = ToLowerStr(activeName);
    bool found = false;

    for (auto& entry : leaderboard)
    {
        if (ToLowerStr(entry.name) == activeLower && entry.mode == currentMode)
        {
            bool isBetter = (currentMode == MODE_SPRINT_40)
                ? (modeTimer < entry.timeSeconds)
                : (score > entry.score);
            if (isBetter)
            {
                entry.name = activeName;
                entry.score = score;
                entry.level = level;
                entry.lines = totalLinesCleared;
                entry.timeSeconds = modeTimer;
            }
            found = true;
            break;
        }
    }

    if (!found)
    {
        leaderboard.push_back({ activeName, score, level, totalLinesCleared, modeTimer, currentMode });
    }

    std::sort(leaderboard.begin(), leaderboard.end(), [](const PlayerScore& a, const PlayerScore& b) {
        if (a.mode != b.mode) return a.mode < b.mode;
        if (a.mode == MODE_SPRINT_40) return a.timeSeconds < b.timeSeconds;
        return a.score > b.score;
        });

    std::ofstream outFile("leaderboard.txt");
    if (outFile.is_open())
    {
        for (const auto& entry : leaderboard)
        {
            outFile << (int)entry.mode << " " << entry.score << " " << entry.level << " " << entry.lines << " " << entry.timeSeconds << "\n" << entry.name << "\n";
        }
        outFile.close();
    }

    RefreshTopScoreForCurrentMode();
}

double Game::GetFallInterval()
{
    double interval = 0.35 - (level - 1) * 0.035;
    return std::max(0.07, interval);
}

Block Game::GetRandomBlock()
{
    if (blocks.empty())
    {
        blocks = GetAllBlocks();
    }
    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

std::vector<Block> Game::GetAllBlocks()
{
    return { IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock() };
}

void Game::Update()
{
    float dt = GetFrameTime();

    if (newHighScoreBannerTimer > 0.0f)
    {
        newHighScoreBannerTimer -= dt;
    }

    if (shakeTimer > 0.0f)
    {
        shakeTimer -= dt;
        if (shakeTimer < 0.0f) shakeTimer = 0.0f;
    }

    // Danger Mode Audio Pitch Boost
    bool danger = !gameOver && !isPaused && IsInDanger();
    SetMusicPitch(music, danger ? 1.12f : 1.0f);

    if (!gameOver && !isPaused)
    {
        if (currentMode == MODE_SPRINT_40)
        {
            modeTimer += dt;
        }
        else if (currentMode == MODE_ULTRA_2MIN)
        {
            modeTimer -= dt;
            if (modeTimer <= 0.0f)
            {
                modeTimer = 0.0f;
                gameOver = true;
                modeCompleted = true;
                PauseMusicStream(music);
                PlaySound(levelUpSound);
                SaveScoreToLeaderboard();
            }
        }

        // Lock Delay Check when piece rests on ground
        if (flashTimer <= 0.0f)
        {
            Block testDown = currentBlock;
            testDown.Move(1, 0);
            if (IsBlockOutside(testDown) || !BlockFits(testDown))
            {
                lockDelayTimer += dt;
                if (lockDelayTimer >= 0.40f)
                {
                    lockDelayTimer = 0.0f;
                    LockBlock();
                }
            }
            else
            {
                lockDelayTimer = 0.0f;
            }
        }
    }

    if (flashTimer > 0.0f)
    {
        flashTimer -= dt;
        if (flashTimer <= 0.0f)
        {
            flashTimer = 0.0f;
            FinishLineClear();
        }
    }

    for (int i = (int)popups.size() - 1; i >= 0; i--)
    {
        popups[i].y -= 45.0f * dt;
        popups[i].timer -= dt;
        if (popups[i].timer <= 0.0f)
        {
            popups.erase(popups.begin() + i);
        }
    }
}

void Game::DrawGhostBlock()
{
    if (gameOver || flashTimer > 0.0f)
    {
        return;
    }
    Block ghost = currentBlock;
    while (!IsBlockOutside(ghost) && BlockFits(ghost))
    {
        ghost.Move(1, 0);
    }
    ghost.Move(-1, 0);
    ghost.DrawGhost(14, 14, GetCurrentPalette().blockColors);
}

void Game::Draw(Font font)
{
    ThemePalette pal = GetCurrentPalette();

    int offsetX = 14;
    int offsetY = 14;
    if (shakeTimer > 0.0f)
    {
        offsetX += (int)((rand() % 3 - 1) * shakeIntensity);
        offsetY += (int)((rand() % 3 - 1) * shakeIntensity);
    }

    // Draw Grid with Shake Offset
    for (int row = 0; row < 20; row++)
    {
        for (int column = 0; column < 10; column++)
        {
            int cellValue = grid.grid[row][column];
            DrawRectangle(column * 39 + offsetX, row * 39 + offsetY, 38, 38, pal.blockColors[cellValue]);
        }
    }

    // Pulsing Red Danger Border when stack reaches top 4 rows
    if (!gameOver && IsInDanger())
    {
        float pulse = 0.45f + 0.45f * sinf((float)GetTime() * 8.0f);
        DrawRectangleLinesEx({ (float)offsetX - 2, (float)offsetY - 2, 394.0f, 784.0f }, 3.0f, Fade(RED, pulse));
    }

    if (!gameOver && flashTimer <= 0.0f)
    {
        Block ghost = currentBlock;
        while (!IsBlockOutside(ghost) && BlockFits(ghost))
        {
            ghost.Move(1, 0);
        }
        ghost.Move(-1, 0);
        ghost.DrawGhost(offsetX, offsetY, pal.blockColors);

        currentBlock.Draw(offsetX, offsetY, pal.blockColors);
    }
    else if (flashTimer > 0.0f)
    {
        float alpha = (flashTimer / 0.16f) * 0.85f;
        for (int row : flashingRows)
        {
            DrawRectangle(offsetX, row * 39 + offsetY, 10 * 39 - 1, 38, Fade(WHITE, alpha));
        }
    }

    // Draw Next & Hold Mini Previews inside Side Panel Boxes
    nextBlock.DrawMini(416, 260, 105, 115, 22, pal.blockColors);
    if (hasHoldBlock)
    {
        holdBlock.DrawMini(531, 260, 105, 115, 22, pal.blockColors);
    }

    // Draw Floating Score / Combo Popups on Grid
    for (const auto& p : popups)
    {
        Vector2 pSize = MeasureTextEx(font, p.text.c_str(), 30, 2);
        float px = 14.0f + (390.0f - pSize.x) / 2.0f;
        DrawTextEx(font, p.text.c_str(), { px + 2, p.y + 2 }, 30, 2, Fade(BLACK, p.timer));
        DrawTextEx(font, p.text.c_str(), { px, p.y }, 30, 2, Fade(p.color, std::min(1.0f, p.timer)));
    }

    // Top-of-Grid NEW HIGH SCORE Banner
    if (newHighScoreBannerTimer > 0.0f && !gameOver)
    {
        DrawRectangleRounded({ 54.0f, 24.0f, 310.0f, 42.0f }, 0.4f, 6, Fade(BLACK, 0.82f));
        const char* recordMsg = "NEW HIGH SCORE!";
        Vector2 recSize = MeasureTextEx(font, recordMsg, 28, 2);
        DrawTextEx(font, recordMsg, { 14.0f + (390.0f - recSize.x) / 2.0f, 32.0f }, 28, 2, YELLOW);
    }
}

void Game::HandleInput()
{
    int keyPressed = GetKeyPressed();
    float dt = GetFrameTime();

    if (keyPressed == KEY_M)
    {
        ToggleMute();
        return;
    }

    if (keyPressed == KEY_P && !gameOver)
    {
        isPaused = !isPaused;
        PlaySound(moveSound);
        return;
    }

    if ((isPaused && !gameOver) || flashTimer > 0.0f)
    {
        return;
    }

    if (gameOver && keyPressed != 0 && keyPressed != KEY_N && keyPressed != KEY_L && keyPressed != KEY_TAB && keyPressed != KEY_F1 && keyPressed != KEY_F2 && keyPressed != KEY_F3)
    {
        gameOver = false;
        Reset();
        PlaySound(moveSound);
        return;
    }

    switch (keyPressed)
    {
    case KEY_UP:
    case KEY_SPACE:
        RotateBlock();
        break;
    case KEY_ENTER:
        HardDrop();
        break;
    case KEY_C:
    case KEY_LEFT_SHIFT:
    case KEY_RIGHT_SHIFT:
        HoldCurrentBlock();
        break;
    }

    if (IsKeyPressed(KEY_LEFT))
    {
        MoveBlockLeft();
        leftHoldTimer = 0.0f;
    }
    else if (IsKeyDown(KEY_LEFT))
    {
        leftHoldTimer += dt;
        if (leftHoldTimer >= 0.16f)
        {
            MoveBlockLeft();
            leftHoldTimer -= 0.05f;
        }
    }
    else
    {
        leftHoldTimer = 0.0f;
    }

    if (IsKeyPressed(KEY_RIGHT))
    {
        MoveBlockRight();
        rightHoldTimer = 0.0f;
    }
    else if (IsKeyDown(KEY_RIGHT))
    {
        rightHoldTimer += dt;
        if (rightHoldTimer >= 0.16f)
        {
            MoveBlockRight();
            rightHoldTimer -= 0.05f;
        }
    }
    else
    {
        rightHoldTimer = 0.0f;
    }

    if (IsKeyPressed(KEY_DOWN))
    {
        MoveBlockDown();
        UpdateScore(0, 1);
        downHoldTimer = 0.0f;
    }
    else if (IsKeyDown(KEY_DOWN))
    {
        downHoldTimer += dt;
        if (downHoldTimer >= 0.12f)
        {
            MoveBlockDown();
            UpdateScore(0, 1);
            downHoldTimer -= 0.045f;
        }
    }
    else
    {
        downHoldTimer = 0.0f;
    }
}

void Game::HoldCurrentBlock()
{
    if (gameOver || !canHold) return;

    PlaySound(rotateSound);
    if (!hasHoldBlock)
    {
        holdBlock = currentBlock;
        holdBlock.ResetPosition();
        hasHoldBlock = true;
        currentBlock = nextBlock;
        nextBlock = GetRandomBlock();
    }
    else
    {
        Block temp = currentBlock;
        currentBlock = holdBlock;
        currentBlock.ResetPosition();
        holdBlock = temp;
        holdBlock.ResetPosition();
    }
    canHold = false;
    lockDelayTimer = 0.0f;
    lockMoveResets = 0;
}

void Game::HardDrop()
{
    if (!gameOver)
    {
        int rowsDropped = 0;
        while (true)
        {
            currentBlock.Move(1, 0);
            if (IsBlockOutside() || !BlockFits())
            {
                currentBlock.Move(-1, 0);
                break;
            }
            rowsDropped++;
        }
        UpdateScore(0, rowsDropped * 2);
        if (rowsDropped > 2) TriggerShake(3.0f, 0.09f);
        LockBlock();
    }
}

void Game::MoveBlockLeft()
{
    if (!gameOver)
    {
        currentBlock.Move(0, -1);
        if (IsBlockOutside() || !BlockFits())
        {
            currentBlock.Move(0, 1);
        }
        else
        {
            PlaySound(moveSound);
            if (lockMoveResets < 10)
            {
                lockDelayTimer = 0.0f;
                lockMoveResets++;
            }
        }
    }
}

void Game::MoveBlockRight()
{
    if (!gameOver)
    {
        currentBlock.Move(0, 1);
        if (IsBlockOutside() || !BlockFits())
        {
            currentBlock.Move(0, -1);
        }
        else
        {
            PlaySound(moveSound);
            if (lockMoveResets < 10)
            {
                lockDelayTimer = 0.0f;
                lockMoveResets++;
            }
        }
    }
}

void Game::MoveBlockDown()
{
    if (!gameOver && flashTimer <= 0.0f)
    {
        currentBlock.Move(1, 0);
        if (IsBlockOutside() || !BlockFits())
        {
            currentBlock.Move(-1, 0);
            // Lock delay handles locking smoothly unless timer exceeded
        }
    }
}

bool Game::IsBlockOutside(Block& block)
{
    std::vector<Position> tiles = block.GetCellPositions();
    for (Position item : tiles)
    {
        if (grid.IsCellOutside(item.row, item.column)) return true;
    }
    return false;
}

bool Game::IsBlockOutside()
{
    return IsBlockOutside(currentBlock);
}

void Game::RotateBlock()
{
    if (!gameOver)
    {
        currentBlock.Rotate();
        // Wall Kick Offsets: Center, Right 1, Left 1, Right 2, Left 2, Up 1
        const int kickOffsets[][2] = { { 0, 0 },{ 0, 1 },{ 0, -1 },{ 0, 2 },{ 0, -2 },{ -1, 0 } };
        bool rotated = false;

        for (int i = 0; i < 6; i++)
        {
            currentBlock.Move(kickOffsets[i][0], kickOffsets[i][1]);
            if (!IsBlockOutside() && BlockFits())
            {
                rotated = true;
                break;
            }
            currentBlock.Move(-kickOffsets[i][0], -kickOffsets[i][1]);
        }

        if (!rotated)
        {
            currentBlock.UndoRotation();
        }
        else
        {
            PlaySound(rotateSound);
            if (lockMoveResets < 10)
            {
                lockDelayTimer = 0.0f;
                lockMoveResets++;
            }
        }
    }
}

void Game::LockBlock()
{
    std::vector<Position> tiles = currentBlock.GetCellPositions();
    for (Position item : tiles)
    {
        grid.grid[item.row][item.column] = currentBlock.id;
    }

    canHold = true;
    lockDelayTimer = 0.0f;
    lockMoveResets = 0;
    downHoldTimer = 0.0f;
    flashingRows = grid.GetFullRows();

    if (!flashingRows.empty())
    {
        PlaySound(clearSound);
        flashTimer = 0.16f;
    }
    else
    {
        PlaySound(dropSound);
        combo = -1;
        currentBlock = nextBlock;
        if (!BlockFits())
        {
            gameOver = true;
            SetMusicPitch(music, 1.0f);
            PauseMusicStream(music);
            PlaySound(gameOverSound);
            SaveScoreToLeaderboard();
        }
        nextBlock = GetRandomBlock();
    }
}

void Game::FinishLineClear()
{
    int rowsCleared = grid.ClearFullRows();
    if (rowsCleared > 0)
    {
        int oldLevel = level;
        combo++;
        totalLinesCleared += rowsCleared;
        level = 1 + (totalLinesCleared / 5);
        UpdateScore(rowsCleared, 0);

        if (rowsCleared == 4)
        {
            TriggerShake(5.5f, 0.18f);
        }

        if (currentMode == MODE_SPRINT_40 && totalLinesCleared >= 40)
        {
            flashingRows.clear();
            gameOver = true;
            modeCompleted = true;
            SetMusicPitch(music, 1.0f);
            PauseMusicStream(music);
            PlaySound(levelUpSound);
            SaveScoreToLeaderboard();
            return;
        }

        if (level > oldLevel)
        {
            PlaySound(levelUpSound);
            AddPopup("LEVEL UP!", YELLOW);
        }
    }

    flashingRows.clear();
    currentBlock = nextBlock;
    if (!BlockFits())
    {
        gameOver = true;
        SetMusicPitch(music, 1.0f);
        PauseMusicStream(music);
        PlaySound(gameOverSound);
        SaveScoreToLeaderboard();
    }
    nextBlock = GetRandomBlock();
}

bool Game::BlockFits(Block& block)
{
    std::vector<Position> tiles = block.GetCellPositions();
    for (Position item : tiles)
    {
        if (!grid.IsCellEmpty(item.row, item.column)) return false;
    }
    return true;
}

bool Game::BlockFits()
{
    return BlockFits(currentBlock);
}

void Game::Reset()
{
    grid.Initialize();
    blocks = GetAllBlocks();
    currentBlock = GetRandomBlock();
    nextBlock = GetRandomBlock();
    hasHoldBlock = false;
    canHold = true;
    modeCompleted = false;
    newHighScoreBeaten = false;
    newHighScoreBannerTimer = 0.0f;
    score = 0;
    level = 1;
    combo = -1;
    totalLinesCleared = 0;
    modeTimer = (currentMode == MODE_ULTRA_2MIN) ? 120.0f : 0.0f;
    isPaused = false;
    flashingRows.clear();
    flashTimer = 0.0f;
    lockDelayTimer = 0.0f;
    lockMoveResets = 0;
    shakeTimer = 0.0f;
    shakeIntensity = 0.0f;
    leftHoldTimer = 0.0f;
    rightHoldTimer = 0.0f;
    downHoldTimer = 0.0f;
    popups.clear();
    RefreshTopScoreForCurrentMode();
    SetMusicPitch(music, 1.0f);
    ResumeMusicStream(music);
}

void Game::UpdateScore(int linesCleared, int moveDownPoints)
{
    int basePoints = 0;
    switch (linesCleared)
    {
    case 1: basePoints = 100 * level; break;
    case 2: basePoints = 300 * level; break;
    case 3: basePoints = 500 * level; break;
    case 4:
        basePoints = 800 * level;
        AddPopup("TETRIS! +" + std::to_string(basePoints), cyan);
        break;
    default: break;
    }

    int comboBonus = 0;
    if (linesCleared > 0 && combo > 0)
    {
        comboBonus = 50 * combo * level;
        AddPopup("COMBO x" + std::to_string(combo + 1) + "! +" + std::to_string(comboBonus), YELLOW);
    }
    else if (linesCleared > 0 && linesCleared < 4)
    {
        AddPopup("+" + std::to_string(basePoints), green);
    }

    score += basePoints + comboBonus + moveDownPoints;

    if (!newHighScoreBeaten && highScore > 0 && score > highScore && currentMode != MODE_SPRINT_40)
    {
        newHighScoreBeaten = true;
        newHighScoreBannerTimer = 3.0f;
        PlaySound(levelUpSound);
    }
}