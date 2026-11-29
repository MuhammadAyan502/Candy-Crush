#include <iostream>
#include <cstdlib>
#include <ctime>
#include <raylib.h>

using namespace std;

const int GRID = 9;
const int CELL = 70;           
const int OFFX = 35;           
const int OFFY = 100;
const int WIN_W = 700;
const int WIN_H = 820;
const int MOVES_LIMIT = 20;    
const int TARGET_SCORE = 6000;
void fillBoard(int color[GRID][GRID], int type[GRID][GRID]){
	for (int i = 0;i < GRID;i++) {
		for (int j = 0; j < GRID;j++) {

			type[i][j] = 0;
			do {
				color[i][j] = rand() %5 +1;
			} while (
				(j >= 2 && color[i][j] == color[i][j - 1] && color[i][j] == color[i][j - 2])
				|| (i >= 2 && color[i][j] == color[i - 1][j] && color[i][j] == color[i - 2][j])
				);

		}
	}
}
void printGrid(int color[GRID][GRID], int type[GRID][GRID])
{
	for (int i = 0; i < GRID; i++)
	{
		for (int j = 0; j < GRID; j++)
			cout << color[i][j] << " ";
		cout << endl;
	}
	cout << endl;
}
bool swapCandies(int color[GRID][GRID], int type[GRID][GRID], int r1, int c1, char DIR) {

	int r2 = r1;
	int c2 = c1;

	switch (DIR) {
	case 'W': case 'w': r2 = r1 - 1;break;
	case 'S': case 's': r2 = r1 + 1;break;
	case 'A': case 'a': c2 = c1 - 1;break;
	case 'D': case 'd': c2 = c1 + 1;break;
	default: return false;
	}
	if (r1 < 0 || r1 >= GRID || c1 < 0 || c1 >= GRID ||
		r2 < 0 || r2 >= GRID || c2 < 0 || c2 >= GRID) {
		cout << "Invalid!";
		return false;
	}
	int temp = color[r1][c1];
	color[r1][c1] = color[r2][c2];
	color[r2][c2] = temp;
	int temp2 = type[r1][c1];
	type[r1][c1] = type[r2][c2];
	type[r2][c2] = temp2;

	return true;

}
int markMatches(int color[GRID][GRID], int mark[GRID][GRID])
{
    int count = 0;

    for (int i = 0; i < GRID; i++)
        for (int j = 0; j < GRID; j++)
            mark[i][j] = 0;

    for (int i = 0; i < GRID; i++)
    {
        for (int j = 0; j <= GRID - 3; j++)
        {
            int c = color[i][j];
            if (c >= 1 && c <= 5 && c == color[i][j + 1] && c == color[i][j + 2])
            {
                mark[i][j] = 1;
                mark[i][j + 1] = 1;
                mark[i][j + 2] = 1;
            }
        }
    }

   
    for (int i = 0; i <= GRID - 3; i++)
    {
        for (int j = 0; j < GRID; j++)
        {
            int c = color[i][j];
            if (c >= 1 && c <= 5 && c == color[i + 1][j] && c == color[i + 2][j])
            {
                mark[i][j] = 1;
                mark[i + 1][j] = 1;
                mark[i + 2][j] = 1;
            }
        }
    }

    for (int i = 0; i < GRID; i++)
        for (int j = 0; j < GRID; j++)
            if (mark[i][j] == 1)
                count++;

    return count;
}


int pointsFor(int c)
{
    switch (c)
    {
    case 1: return 30;
    case 2: return 30;
    case 3: return 40;
    case 4: return 50;
    case 5: return 60;
    default: return 0;
    }
}


int scoreMarked(int color[GRID][GRID], int mark[GRID][GRID])
{
    int total = 0;
    for (int i = 0; i < GRID; i++)
        for (int j = 0; j < GRID; j++)
            if (mark[i][j] == 1)
                total += pointsFor(color[i][j]);
    return total;
}


void crushMarked(int color[GRID][GRID], int type[GRID][GRID], int mark[GRID][GRID])
{
    for (int i = 0; i < GRID; i++)
        for (int j = 0; j < GRID; j++)
            if (mark[i][j] == 1)
            {
                color[i][j] = 0;
                type[i][j] = 0;
            }
}


void applyGravity(int color[GRID][GRID], int type[GRID][GRID])
{
    for (int j = 0; j < GRID; j++)
    {
        int write = GRID - 1;                    

        for (int i = GRID - 1; i >= 0; i--)      
        {
            if (color[i][j] != 0)
            {
                color[write][j] = color[i][j];
                type[write][j] = type[i][j];
                write--;                         
            }
        }

        for (int i = write; i >= 0; i--)         
        {
            color[i][j] = 0;
            type[i][j] = 0;
        }
    }
}


void refillBoard(int color[GRID][GRID], int type[GRID][GRID])
{
    for (int i = 0; i < GRID; i++)
        for (int j = 0; j < GRID; j++)
            if (color[i][j] == 0)
            {
                color[i][j] = rand() % 5 + 1;
                type[i][j] = 0;
            }
}



int horizontalRun(int color[GRID][GRID], int r, int c)
{
    int count = 1;

    for (int j = c - 1; j >= 0 && color[r][j] == color[r][c]; j--)       
        count++;
    for (int j = c + 1; j < GRID && color[r][j] == color[r][c]; j++)    
        count++;

    return count;
}


int verticalRun(int color[GRID][GRID], int r, int c)
{
    int count = 1;

    for (int i = r - 1; i >= 0 && color[i][c] == color[r][c]; i--)     
        count++;
    for (int i = r + 1; i < GRID && color[i][c] == color[r][c]; i++)     
        count++;

    return count;
}

int countMarks(int mark[GRID][GRID])
{
    int count = 0;
    for (int i = 0; i < GRID; i++)
        for (int j = 0; j < GRID; j++)
            if (mark[i][j] == 1)
                count++;
    return count;
}

void makeSpecial(int color[GRID][GRID], int type[GRID][GRID], int mark[GRID][GRID], int r, int c)
{
    if (r < 0 || r >= GRID || c < 0 || c >= GRID)   
        return;
    if (mark[r][c] != 1)                            
        return;
    if (type[r][c] != 0)                          
        return;

    int h = horizontalRun(color, r, c);
    int v = verticalRun(color, r, c);

    if (h >= 5 || v >= 5)
    {
        type[r][c] = 4;
        color[r][c] = 6;
        mark[r][c] = 0;
    }
    else if (h >= 3 && v >= 3)
    {
        type[r][c] = 3;
        mark[r][c] = 0;
    }
    else if (h == 4)
    {
        type[r][c] = 2;
        mark[r][c] = 0;
    }
    else if (v == 4)
    {
        type[r][c] = 1;
        mark[r][c] = 0;
    }
}


void activateSpecials(int color[GRID][GRID], int type[GRID][GRID], int mark[GRID][GRID])
{
    int before;
    int after = countMarks(mark);

    do
    {
        before = after;

        for (int i = 0; i < GRID; i++)
        {
            for (int j = 0; j < GRID; j++)
            {
                if (mark[i][j] != 1)
                    continue;

                if (type[i][j] == 1)                   
                {
                    for (int k = 0; k < GRID; k++)
                        mark[i][k] = 1;
                }
                else if (type[i][j] == 2)                
                {
                    for (int k = 0; k < GRID; k++)
                        mark[k][j] = 1;
                }
                else if (type[i][j] == 3)                  
                {
                    for (int a = i - 1; a <= i + 1; a++)
                        for (int b = j - 1; b <= j + 1; b++)
                            if (a >= 0 && a < GRID && b >= 0 && b < GRID)
                                mark[a][b] = 1;
                }
            }
        }

        after = countMarks(mark);
    } while (after != before);          
}


bool bombSwap(int color[GRID][GRID], int type[GRID][GRID], int mark[GRID][GRID],
    int r1, int c1, int r2, int c2)
{
    bool bomb1 = (type[r1][c1] == 4);
    bool bomb2 = (type[r2][c2] == 4);

    if (!bomb1 && !bomb2)
        return false;                   

    for (int i = 0; i < GRID; i++)       
        for (int j = 0; j < GRID; j++)
            mark[i][j] = 0;

    if (bomb1 && bomb2)                 
    {
        for (int i = 0; i < GRID; i++)
            for (int j = 0; j < GRID; j++)
                mark[i][j] = 1;
        return true;
    }

  
    int target, otype;
    if (bomb1) { target = color[r2][c2]; otype = type[r2][c2]; }
    else { target = color[r1][c1]; otype = type[r1][c1]; }

    for (int i = 0; i < GRID; i++)
        for (int j = 0; j < GRID; j++)
            if (color[i][j] == target)
            {
                mark[i][j] = 1;
                if (otype != 0)
                    type[i][j] = otype;
            }
    mark[r1][c1] = 1;                   
    mark[r2][c2] = 1;
    return true;
}

int resolveBoard(int color[GRID][GRID], int type[GRID][GRID], int mark[GRID][GRID],
    int r1, int c1, int r2, int c2)
{
    int total = 0;
    bool firstPass = true;

    while (markMatches(color, mark) > 0)
    {
        if (firstPass)
        {
            makeSpecial(color, type, mark, r1, c1);
            makeSpecial(color, type, mark, r2, c2);
            firstPass = false;
        }
        activateSpecials(color, type, mark);
        total += scoreMarked(color, mark);
        crushMarked(color, type, mark);
        applyGravity(color, type);
        refillBoard(color, type);
    }
    return total;
}


int playTurn(int color[GRID][GRID], int type[GRID][GRID], int mark[GRID][GRID],
    int r1, int c1, int r2, int c2, char d)
{
    swapCandies(color, type, r1, c1, d);
    bool bomb = bombSwap(color, type, mark, r1, c1, r2, c2);

    if (!bomb && markMatches(color, mark) == 0)
    {
        swapCandies(color, type, r1, c1, d);      
        return -1;
    }

    int points = 0;

    if (bomb)                                      
    {
        activateSpecials(color, type, mark);
        points += scoreMarked(color, mark);
        crushMarked(color, type, mark);
        applyGravity(color, type);
        refillBoard(color, type);
        points += resolveBoard(color, type, mark, -1, -1, -1, -1);
    }
    else
    {
        points += resolveBoard(color, type, mark, r1, c1, r2, c2);
    }
    return points;
}

bool hasValidMove(int color[GRID][GRID], int type[GRID][GRID], int mark[GRID][GRID])
{
    for (int i = 0; i < GRID; i++)
    {
        for (int j = 0; j < GRID; j++)
        {
            if (type[i][j] == 4)
                return true;

            if (j + 1 < GRID)
            {
                swapCandies(color, type, i, j, 'D');
                bool ok = (markMatches(color, mark) > 0);
                swapCandies(color, type, i, j, 'D');  
                if (ok) return true;
            }
            if (i + 1 < GRID)
            {
                swapCandies(color, type, i, j, 'S');
                bool ok = (markMatches(color, mark) > 0);
                swapCandies(color, type, i, j, 'S');  
                if (ok) return true;
            }
        }
    }
    return false;
}

char directionBetween(int r1, int c1, int r2, int c2)
{
    if (r2 == r1 - 1 && c2 == c1) return 'W';
    if (r2 == r1 + 1 && c2 == c1) return 'S';
    if (r2 == r1 && c2 == c1 - 1) return 'A';
    if (r2 == r1 && c2 == c1 + 1) return 'D';
    return 'X';
}


Color candyColor(int c)
{
    switch (c)
    {
    case 1: return RED;
    case 2: return YELLOW;
    case 3: return GREEN;
    case 4: return BLUE;
    case 5: return ORANGE;
    case 6: return BLACK;       
    default: return DARKGRAY;
    }
}

void drawBoard(int color[GRID][GRID], int type[GRID][GRID], int selR, int selC)
{
    for (int i = 0; i < GRID; i++)
    {
        for (int j = 0; j < GRID; j++)
        {
            int x = OFFX + j * CELL;
            int y = OFFY + i * CELL;

            DrawRectangle(x, y, CELL - 4, CELL - 4, DARKBLUE);       

            if (color[i][j] != 0)
            {
                int cx = x + (CELL - 4) / 2;                          
                int cy = y + (CELL - 4) / 2;

                DrawCircle(cx, cy, CELL / 2 - 10, candyColor(color[i][j]));
                DrawCircle(cx - 10, cy - 10, 6, Fade(WHITE, 0.5f));   

                if (type[i][j] == 1)                                  
                    DrawRectangle(cx - 20, cy - 3, 40, 6, WHITE);
                if (type[i][j] == 2)                                 
                    DrawRectangle(cx - 3, cy - 20, 6, 40, WHITE);
                if (type[i][j] == 3)                                  
                    DrawRectangleLines(cx - 18, cy - 18, 36, 36, WHITE);
                if (type[i][j] == 4)                                 
                {
                    DrawCircle(cx - 12, cy - 6, 5, RED);
                    DrawCircle(cx + 12, cy - 6, 5, YELLOW);
                    DrawCircle(cx, cy + 12, 5, GREEN);
                    DrawCircle(cx, cy - 14, 5, BLUE);
                    DrawCircle(cx + 14, cy + 10, 4, ORANGE);
                    DrawCircle(cx - 14, cy + 10, 4, ORANGE);
                }
            }

            if (i == selR && j == selC)                              
                DrawRectangleLines(x, y, CELL - 4, CELL - 4, WHITE);
        }
    }
}

// Draws text horizontally centred in the window.
void drawCentered(const char* text, int y, int size, Color col)
{
    DrawText(text, (WIN_W - MeasureText(text, size)) / 2, y, size, col);
}



int main()
{
    int color[GRID][GRID];
    int type[GRID][GRID];
    int mark[GRID][GRID];

    int score = 0;
    int moves = MOVES_LIMIT;
    int state = 0;
    int selR = -1, selC = -1;
    int messageTimer = 0;

    srand((unsigned)time(0));
    fillBoard(color, type);

    InitWindow(WIN_W, WIN_H, "Candy Crush");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        bool startNew = false;

        if (state == 0)
        {
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) || IsKeyPressed(KEY_ENTER))
                startNew = true;
        }
        else if (state == 2)
        {
            if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_ENTER))
                startNew = true;
        }
        else if (state == 1 && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            int x = GetMouseX();
            int y = GetMouseY();

            if (x >= OFFX && y >= OFFY)
            {
                int c = (x - OFFX) / CELL;
                int r = (y - OFFY) / CELL;

                if (r < GRID && c < GRID)
                {
                    if (selR == -1)
                    {
                        selR = r;
                        selC = c;
                    }
                    else
                    {
                        char d = directionBetween(selR, selC, r, c);
                        if (d == 'X')
                        {
                            selR = r;
                            selC = c;
                        }
                        else
                        {
                            int points = playTurn(color, type, mark, selR, selC, r, c, d);
                            if (points >= 0)
                            {
                                score += points;
                                moves--;

                                if (moves == 0)
                                {
                                    state = 2;
                                }
                                else if (!hasValidMove(color, type, mark))
                                {
                                    fillBoard(color, type);
                                    messageTimer = 120;
                                }
                            }
                            selR = -1;
                            selC = -1;
                        }
                    }
                }
            }
        }

        if (startNew)
        {
            fillBoard(color, type);
            score = 0;
            moves = MOVES_LIMIT;
            selR = -1;
            selC = -1;
            messageTimer = 0;
            state = 1;
        }

        BeginDrawing();
        ClearBackground(Color{ 20, 20, 40, 255 });

        if (state == 0)
        {
            drawCentered("CANDY CRUSH", 120, 70, ORANGE);
            drawCentered("Swap two neighbouring candies to make 3 or more in a row.", 260, 20, WHITE);
            drawCentered("4 in a line = striped candy", 310, 20, YELLOW);
            drawCentered("5 in a line = color bomb (swap it with any candy)", 340, 20, YELLOW);
            drawCentered("L or T shape = wrapped candy", 370, 20, YELLOW);
            drawCentered("Reach the target score before you run out of moves.", 420, 20, WHITE);
            drawCentered(TextFormat("Target: %d points in %d moves", TARGET_SCORE, MOVES_LIMIT), 470, 24, GREEN);
            drawCentered("Click or press ENTER to start", 600, 30, WHITE);
        }
        else
        {
            DrawText(TextFormat("Score: %d", score), 35, 20, 26, WHITE);
            DrawText(TextFormat("Moves: %d", moves), 290, 20, 26, WHITE);
            DrawText(TextFormat("Target: %d", TARGET_SCORE), 480, 20, 26, GREEN);

            int barWidth = score * (GRID * CELL - 4) / TARGET_SCORE;
            if (barWidth > GRID * CELL - 4)
                barWidth = GRID * CELL - 4;
            DrawRectangle(OFFX, 62, GRID * CELL - 4, 16, DARKGRAY);
            DrawRectangle(OFFX, 62, barWidth, 16, GREEN);

            drawBoard(color, type, selR, selC);

            if (messageTimer > 0)
            {
                drawCentered("No moves left - board reshuffled!", 760, 24, YELLOW);
                messageTimer--;
            }

            if (state == 2)
            {
                DrawRectangle(0, 0, WIN_W, WIN_H, Fade(BLACK, 0.7f));
                if (score >= TARGET_SCORE)
                    drawCentered("YOU WIN!", 300, 70, GREEN);
                else
                    drawCentered("YOU LOSE", 300, 70, RED);
                drawCentered(TextFormat("Final score: %d / %d", score, TARGET_SCORE), 400, 30, WHITE);
                drawCentered("Press R to play again", 480, 26, WHITE);
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}