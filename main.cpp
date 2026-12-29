#include "raylib.h"
#include <vector>

const int cellSize = 50;
const int gridWidth = 11;
const int gridHeight = 14;
const int panelHeight = 50;
const int wallThickness = 8;

struct Pawn
{
    int x;
    int y;
    int player;
    Color color;
};

struct Wall
{
    int x;
    int y;
    bool vertical;
};


bool canPlaceWall(const std::vector<Wall>& walls, const Wall& newWall)
{
    for (const Wall& wall : walls)
    {

        if (wall.x == newWall.x && wall.y == newWall.y) {
            return false;
        }


        if (wall.vertical && newWall.vertical && wall.x == newWall.x) {
            if (wall.y == newWall.y - 1 || wall.y == newWall.y + 1) {
                return false;
            }
        }


        if (!wall.vertical && !newWall.vertical && wall.y == newWall.y) {
            if (wall.x == newWall.x - 1 || wall.x == newWall.x + 1) {
                return false;
            }
        }
    }

    return true;
}


bool isBlocked(const std::vector<Wall>& walls, int x, int y, int dirX, int dirY)
{
    for (const Wall& wall : walls)
    {
        if (wall.vertical && dirX != 0)
        {

            int wallX = (dirX == 1) ? x : x - 1;

            if (wall.x == wallX && (wall.y == y || wall.y == y - 1)) {
                return true;
            }
        }

        if (!wall.vertical && dirY != 0)
        {

            int wallY = (dirY == 1) ? y : y - 1;

            if (wall.y == wallY && (wall.x == x || wall.x == x - 1)) {
                return true;
            }
        }
    }

    return false;
}

bool isOnBoard(int x, int y)
{
    return x >= 0 && x < gridWidth && y >= 0 && y < gridHeight;
}


bool isPawnAt(const std::vector<Pawn>& pawns, int x, int y)
{
    for (const Pawn& pawn : pawns)
    {
        if (pawn.x == x && pawn.y == y) {
            return true;
        }
    }

    return false;
}


bool hasWon(const std::vector<Pawn>& pawns, int player)
{
    int goalY = (player == 0) ? 10 : 3;

    for (const Pawn& pawn : pawns)
    {
        if (pawn.player == player)
        {
            bool onGoal = pawn.y == goalY && (pawn.x == 3 || pawn.x == 7);

            if (!onGoal) {
                return false;
            }
        }
    }

    return true;
}


bool hasPath(const std::vector<Wall>& walls, int startX, int startY, int goalX, int goalY)
{
    const int dirsX[4] = {1, -1, 0, 0};
    const int dirsY[4] = {0, 0, 1, -1};

    std::vector<bool> visited(gridWidth * gridHeight, false);
    std::vector<int> toCheck;

    toCheck.push_back(startY * gridWidth + startX);
    visited[startY * gridWidth + startX] = true;

    while (!toCheck.empty())
    {

        int cell = toCheck.back();
        toCheck.pop_back();

        int x = cell % gridWidth;
        int y = cell / gridWidth;

        if (x == goalX && y == goalY) {
            return true;
        }


        for (int i = 0; i < 4; i++)
        {
            int nextX = x + dirsX[i];
            int nextY = y + dirsY[i];

            if (!isOnBoard(nextX, nextY)) {
                continue;
            }

            int nextCell = nextY * gridWidth + nextX;

            if (!visited[nextCell] && !isBlocked(walls, x, y, dirsX[i], dirsY[i]))
            {
                visited[nextCell] = true;
                toCheck.push_back(nextCell);
            }
        }
    }

    return false;
}


bool keepsPathsOpen(std::vector<Wall> walls, const std::vector<Pawn>& pawns, const Wall& newWall)
{
    walls.push_back(newWall);

    for (const Pawn& pawn : pawns)
    {
        int goalY = (pawn.player == 0) ? 10 : 3;

        if (!hasPath(walls, pawn.x, pawn.y, 3, goalY) || !hasPath(walls, pawn.x, pawn.y, 7, goalY)) {
            return false;
        }
    }

    return true;
}

void drawWall(const Wall& wall, Color color)
{
    if (wall.vertical)
    {
        int lineX = (wall.x + 1) * cellSize;
        DrawRectangle(lineX - wallThickness / 2, wall.y * cellSize, wallThickness, cellSize * 2, color);
    }
    else
    {
        int lineY = (wall.y + 1) * cellSize;
        DrawRectangle(wall.x * cellSize, lineY - wallThickness / 2, cellSize * 2, wallThickness, color);
    }
}

int main()
{
    InitWindow(gridWidth * cellSize, gridHeight * cellSize + panelHeight, "Blockade");
    SetTargetFPS(60);

    const std::vector<Pawn> startPawns = {
        {3, 3, 0, RED},
        {7, 3, 0, RED},
        {3, 10, 1, YELLOW},
        {7, 10, 1, YELLOW}
    };

    std::vector<Pawn> pawns = startPawns;

    std::vector<Wall> walls;
    std::vector<int> verticalLeft = {9, 9};
    std::vector<int> horizontalLeft = {9, 9};

    int currentPlayer = 0;
    int movesLeft = 2;
    int selected = 0;
    bool placingWall = false;
    bool wallVertical = true;
    int winner = -1;

    while (!WindowShouldClose())
    {

        int mouseCellX = GetMouseX() / cellSize;
        int mouseCellY = GetMouseY() / cellSize;


        Wall preview = {mouseCellX, mouseCellY, wallVertical};
        if (preview.x > gridWidth - 2) {
            preview.x = gridWidth - 2;
        }
        if (preview.y > gridHeight - 2) {
            preview.y = gridHeight - 2;
        }


        bool wallAllowed = false;
        if (placingWall)
        {
            int wallsLeft = wallVertical ? verticalLeft[currentPlayer] : horizontalLeft[currentPlayer];
            wallAllowed = wallsLeft > 0 && canPlaceWall(walls, preview) && keepsPathsOpen(walls, pawns, preview);
        }

        bool turnOver = false;

        if (winner != -1)
        {

            if (IsKeyPressed(KEY_R))
            {
                pawns = startPawns;
                walls.clear();
                verticalLeft = {9, 9};
                horizontalLeft = {9, 9};
                currentPlayer = 0;
                movesLeft = 2;
                selected = 0;
                placingWall = false;
                winner = -1;
            }
        }
        else if (!placingWall)
        {

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && movesLeft == 2)
            {
                for (int i = 0; i < static_cast<int>(pawns.size()); i++)
                {
                    if (pawns[i].x == mouseCellX && pawns[i].y == mouseCellY && pawns[i].player == currentPlayer)
                    {
                        selected = i;
                    }
                }
            }


            Pawn& pawn = pawns[selected];

            int dirX = 0;
            int dirY = 0;

            if (IsKeyPressed(KEY_RIGHT)) {
                dirX = 1;
            }
            else if (IsKeyPressed(KEY_LEFT)) {
                dirX = -1;
            }
            else if (IsKeyPressed(KEY_DOWN)) {
                dirY = 1;
            }
            else if (IsKeyPressed(KEY_UP)) {
                dirY = -1;
            }

            if (dirX != 0 || dirY != 0)
            {
                int newX = pawn.x + dirX;
                int newY = pawn.y + dirY;

                bool canMove = isOnBoard(newX, newY) && !isBlocked(walls, pawn.x, pawn.y, dirX, dirY);


                if (canMove && isPawnAt(pawns, newX, newY))
                {
                    int landX = newX + dirX;
                    int landY = newY + dirY;

                    canMove = isOnBoard(landX, landY)
                        && !isBlocked(walls, newX, newY, dirX, dirY)
                        && !isPawnAt(pawns, landX, landY);

                    newX = landX;
                    newY = landY;
                }

                if (canMove)
                {
                    pawn.x = newX;
                    pawn.y = newY;
                    movesLeft--;

                    if (hasWon(pawns, currentPlayer)) {
                        winner = currentPlayer;
                    }
                }
            }


            if (winner == -1 && (movesLeft == 0 || (movesLeft == 1 && IsKeyPressed(KEY_SPACE))))
            {
                if (verticalLeft[currentPlayer] + horizontalLeft[currentPlayer] > 0) {
                    placingWall = true;
                }
                else {
                    turnOver = true;
                }
            }
        }
        else
        {

            if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) {
                wallVertical = !wallVertical;
            }

            else if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && wallAllowed)
            {
                walls.push_back(preview);
                turnOver = true;

                if (preview.vertical) {
                    verticalLeft[currentPlayer]--;
                }
                else {
                    horizontalLeft[currentPlayer]--;
                }
            }
        }


        if (turnOver)
        {
            currentPlayer = 1 - currentPlayer;
            movesLeft = 2;
            selected = currentPlayer * 2;
            placingWall = false;
        }

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);

        // The board
        for (int x = 0; x <= gridWidth; x++) {
            DrawLine(x * cellSize, 0, x * cellSize, gridHeight * cellSize, DARKGRAY);
        }

        for (int y = 0; y <= gridHeight; y++) {
            DrawLine(0, y * cellSize, gridWidth * cellSize, y * cellSize, DARKGRAY);
        }

        // The starting cells, in a faded colour
        for (const Pawn& start : startPawns)
        {
            DrawRectangle(start.x * cellSize, start.y * cellSize, cellSize, cellSize, Fade(start.color, 0.3f));
        }

        // The pawns
        for (const Pawn& p : pawns)
        {
            DrawRectangle(p.x * cellSize, p.y * cellSize, cellSize, cellSize, p.color);
        }

        // A black dot on the selected pawn
        int dotX = pawns[selected].x * cellSize + cellSize / 2;
        int dotY = pawns[selected].y * cellSize + cellSize / 2;
        DrawCircle(dotX, dotY, 8, BLACK);

        // The walls
        for (const Wall& wall : walls)
        {
            if (wall.vertical) {
                drawWall(wall, GREEN);
            }
            else {
                drawWall(wall, BLUE);
            }
        }


        if (placingWall) {
            drawWall(preview, wallAllowed ? LIGHTGRAY : MAROON);
        }


        int textY = gridHeight * cellSize + 15;
        const char* action = placingWall ? "place a wall" : "move a pawn";
        DrawText(action, 10, textY, 20, pawns[selected].color);
        DrawText(TextFormat("Vertical: %i   Horizontal: %i", verticalLeft[currentPlayer], horizontalLeft[currentPlayer]), 230, textY, 20, WHITE);


        if (winner != -1)
        {
            const char* message = (winner == 0) ? "Red wins!" : "Yellow wins!";
            Color messageColor = (winner == 0) ? RED : YELLOW;
            const char* hint = "Press R to play again";

            int boardWidth = gridWidth * cellSize;
            int middleY = gridHeight * cellSize / 2;

            DrawRectangle(0, middleY - 60, boardWidth, 120, BLACK);
            DrawText(message, (boardWidth - MeasureText(message, 50)) / 2, middleY - 45, 50, messageColor);
            DrawText(hint, (boardWidth - MeasureText(hint, 20)) / 2, middleY + 20, 20, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
