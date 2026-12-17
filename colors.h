#pragma once
#include <raylib.h>
#include <vector>
#include <string>

extern const Color darkGrey;
extern const Color green;
extern const Color red;
extern const Color orange;
extern const Color yellow;
extern const Color purple;
extern const Color cyan;
extern const Color blue;
extern const Color lightBlue;
extern const Color darkBlue;

enum ThemeType
{
    THEME_CLASSIC = 0,
    THEME_NEON,
    THEME_GAMEBOY
};

struct ThemePalette
{
    std::string name;
    Color bg;
    Color panel;
    Color gridEmpty;
    Color accent;
    std::vector<Color> blockColors;
};

ThemePalette GetThemePalette(ThemeType theme);
std::vector<Color> GetCellColors();