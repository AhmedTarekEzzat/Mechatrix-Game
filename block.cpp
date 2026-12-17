#include "block.h"
#include <algorithm>

Block::Block()
{
    cellSize = 39;
    rotationState = 0;
    rowOffset = 0;
    columnOffset = 0;
}

void Block::Draw(int offsetX, int offsetY, const std::vector<Color>& paletteColors)
{
    std::vector<Position> tiles = GetCellPositions();
    for (Position item : tiles)
    {
        DrawRectangle(item.column * cellSize + offsetX, item.row * cellSize + offsetY, cellSize - 1, cellSize - 1, paletteColors[id]);
    }
}

void Block::DrawMini(int boxX, int boxY, int boxWidth, int boxHeight, int miniSize, const std::vector<Color>& paletteColors)
{
    std::vector<Position> tiles = cells[0];
    int minR = 10, maxR = -1, minC = 10, maxC = -1;
    for (Position item : tiles)
    {
        minR = std::min(minR, item.row);
        maxR = std::max(maxR, item.row);
        minC = std::min(minC, item.column);
        maxC = std::max(maxC, item.column);
    }

    int shapeWidth = (maxC - minC + 1) * miniSize;
    int shapeHeight = (maxR - minR + 1) * miniSize;
    int startX = boxX + (boxWidth - shapeWidth) / 2;
    int startY = boxY + (boxHeight - shapeHeight) / 2;

    for (Position item : tiles)
    {
        int x = startX + (item.column - minC) * miniSize;
        int y = startY + (item.row - minR) * miniSize;
        DrawRectangle(x, y, miniSize - 1, miniSize - 1, paletteColors[id]);
    }
}

void Block::DrawGhost(int offsetX, int offsetY, const std::vector<Color>& paletteColors)
{
    std::vector<Position> tiles = GetCellPositions();
    Color ghostFill = Fade(paletteColors[id], 0.18f);
    Color ghostBorder = Fade(paletteColors[id], 0.65f);
    for (Position item : tiles)
    {
        float x = (float)(item.column * cellSize + offsetX);
        float y = (float)(item.row * cellSize + offsetY);
        float size = (float)(cellSize - 1);
        DrawRectangle((int)x, (int)y, (int)size, (int)size, ghostFill);
        DrawRectangleLinesEx({ x, y, size, size }, 2.0f, ghostBorder);
    }
}

void Block::Move(int rows, int columns)
{
    rowOffset += rows;
    columnOffset += columns;
}

void Block::ResetPosition()
{
    rotationState = 0;
    rowOffset = (id == 3) ? -1 : 0;
    columnOffset = (id == 4) ? 4 : 3;
}

std::vector<Position> Block::GetCellPositions()
{
    std::vector<Position> tiles = cells[rotationState];
    std::vector<Position> movedTiles;
    for (Position item : tiles)
    {
        Position newPos = Position(item.row + rowOffset, item.column + columnOffset);
        movedTiles.push_back(newPos);
    }
    return movedTiles;
}

void Block::Rotate()
{
    rotationState++;
    if (rotationState == (int)cells.size())
    {
        rotationState = 0;
    }
}

void Block::UndoRotation()
{
    rotationState--;
    if (rotationState == -1)
    {
        rotationState = cells.size() - 1;
    }
}