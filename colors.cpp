#include "colors.h"

const Color darkGrey = { 26, 31, 40, 255 };
const Color green = { 47, 230, 23, 255 };
const Color red = { 232, 18, 18, 255 };
const Color orange = { 226, 116, 17, 255 };
const Color yellow = { 237, 234, 4, 255 };
const Color purple = { 166, 0, 247, 255 };
const Color cyan = { 21, 204, 209, 255 };
const Color blue = { 13, 64, 216, 255 };
const Color lightBlue = { 59, 85, 162, 255 };
const Color darkBlue = { 44, 44, 127, 255 };

ThemePalette GetThemePalette(ThemeType theme)
{
    if (theme == THEME_NEON)
    {
        return {
            "NEON CYBER",
            { 10, 10, 22, 255 },      // bg
            { 24, 24, 52, 255 },      // panel
            { 16, 18, 34, 255 },      // gridEmpty
            { 0, 255, 210, 255 },     // accent
            {
                { 16, 18, 34, 255 },
                { 57, 255, 20, 255 },
                { 255, 20, 100, 255 },
                { 255, 140, 0, 255 },
                { 255, 240, 31, 255 },
                { 210, 40, 255, 255 },
                { 0, 245, 255, 255 },
                { 45, 110, 255, 255 }
            }
        };
    }
    else if (theme == THEME_GAMEBOY)
    {
        return {
            "GAMEBOY",
            { 15, 56, 15, 255 },      // bg (أغمق أخضر)
            { 34, 78, 34, 255 },      // panel (أخضر متوسط للبوكسات)
            { 20, 64, 20, 255 },      // gridEmpty (غامق عشان المكعبات الفاتحة تبان بوضوح)
            { 155, 188, 15, 255 },    // accent
            {
                { 20, 64, 20, 255 },     // 0: Empty Cell (غامق)
                { 155, 188, 15, 255 },   // 1: I/Z Block (أفتح درجة)
                { 115, 155, 25, 255 },   // 2: J Block
                { 175, 205, 30, 255 },   // 3: L Block
                { 139, 172, 15, 255 },   // 4: O Block
                { 95, 138, 35, 255 },    // 5: S Block
                { 165, 198, 22, 255 },   // 6: T Block
                { 125, 165, 20, 255 }    // 7: Extra
            }
        };
    }

    return {
        "CLASSIC",
        darkBlue,
        lightBlue,
        darkGrey,
        cyan,
        { darkGrey, green, red, orange, yellow, purple, cyan, blue }
    };
}

std::vector<Color> GetCellColors()
{
    return { darkGrey, green, red, orange, yellow, purple, cyan, blue };
}