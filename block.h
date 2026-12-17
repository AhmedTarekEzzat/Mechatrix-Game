#pragma once
#include <vector>
#include <map>
#include "position.h"
#include "colors.h"

class Block
{
public:
    Block();
    void Draw(int offsetX, int offsetY, const std::vector<Color>& paletteColors);
    void DrawMini(int boxX, int boxY, int boxWidth, int boxHeight, int miniSize, const std::vector<Color>& paletteColors);
    void DrawGhost(int offsetX, int offsetY, const std::vector<Color>& paletteColors);
    void Move(int rows, int columns);
    void ResetPosition();
    std::vector<Position> GetCellPositions();
    void Rotate();
    void UndoRotation();
    int id;
    std::map<int, std::vector<Position>> cells;

private:
    int cellSize;
    int rotationState;
    int rowOffset;
    int columnOffset;
};