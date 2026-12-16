#include <windows.h>
#include <graphics.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>

struct LeaderEntry
{
    char name[16];
    int score;
};

struct Particle
{
    float x, y, vx, vy;
    int life, col;
};

struct LaserWall
{
    int x, y, len, horiz;
};

void initLeaderboard(LeaderEntry board[4][5])
{
    for (int c = 0; c < 4; c++)
    {
        for (int r = 0; r < 5; r++)
        {
            snprintf(board[c][r].name, sizeof(board[c][r].name), "---");
            board[c][r].score = 0;
        }
    }
}

void saveLeaderboard(LeaderEntry board[4][5])
{
    FILE *f = fopen("snake_board.txt", "w");
    if (f)
    {
        for (int c = 0; c < 4; c++)
        {
            for (int r = 0; r < 5; r++)
            {
                fprintf(f, "%d %s\n", board[c][r].score, board[c][r].name);
            }
        }
        fclose(f);
    }
}

void loadLeaderboard(LeaderEntry board[4][5])
{
    initLeaderboard(board);
    FILE *f = fopen("snake_board.txt", "r");
    if (f)
    {
        for (int c = 0; c < 4; c++)
        {
            for (int r = 0; r < 5; r++)
            {
                int sc = 0;
                char nm[32] = "---";
                if (fscanf(f, "%d %15s", &sc, nm) == 2)
                {
                    board[c][r].score = sc;
                    snprintf(board[c][r].name, sizeof(board[c][r].name), "%s", nm);
                }
            }
        }
        fclose(f);
    }
}

void submitScore(LeaderEntry board[4][5], int diff, const char *playerName, int score)
{
    if (score <= 0)
        return;
    char clean[16];
    snprintf(clean, sizeof(clean), "%s", strlen(playerName) > 0 ? playerName : "ƒ≈Õ»—");
    for (int i = 0; clean[i] != '\0'; i++)
    {
        if (clean[i] == ' ')
            clean[i] = '_';
    }
    int pos = -1;
    for (int r = 0; r < 5; r++)
    {
        if (score > board[diff][r].score)
        {
            pos = r;
            break;
        }
    }
    if (pos != -1)
    {
        for (int r = 4; r > pos; r--)
        {
            board[diff][r] = board[diff][r - 1];
        }
        board[diff][pos].score = score;
        snprintf(board[diff][pos].name, sizeof(board[diff][pos].name), "%s", clean);
        saveLeaderboard(board);
    }
}

void playTone(int freq, int dur, int soundOn)
{
    if (soundOn)
        Beep(freq, dur);
}

void spawnSparks(Particle parts[], int maxP, int gx, int gy, int col)
{
    int spawned = 0;
    for (int i = 0; i < maxP && spawned < 12; i++)
    {
        if (parts[i].life <= 0)
        {
            parts[i].x = (float)gx;
            parts[i].y = (float)gy;
            parts[i].vx = (float)((rand() % 9) - 4);
            parts[i].vy = (float)((rand() % 9) - 4);
            parts[i].life = 14 + rand() % 8;
            parts[i].col = col;
            spawned++;
        }
    }
}

int getSkinColor(int skin, int idx, int tick, int ghost, int slow)
{
    if (ghost > 0 && (tick % 2 == 0))
        return LIGHTMAGENTA;
    if (idx == 0)
        return WHITE;
    if (slow > 0)
        return LIGHTCYAN;
    if (skin == 0)
        return LIGHTGREEN;
    if (skin == 1)
        return LIGHTBLUE;
    if (skin == 2)
        return YELLOW;
    int rainbow[5] = {LIGHTRED, YELLOW, LIGHTGREEN, LIGHTCYAN, LIGHTMAGENTA};
    return rainbow[(idx + tick / 3) % 5];
}

void drawHead(int px, int py, int dx, int dy, int headType, int nearFood, int tick)
{
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(px + 2, py + 2, px + 18, py + 18);

    if (headType == 1)
    {
        setcolor(YELLOW);
        if (dx != 0)
        {
            line(px + 4, py + 2, px + 1, py - 2);
            line(px + 4, py + 18, px + 1, py + 22);
        }
        else
        {
            line(px + 2, py + 4, px - 2, py + 1);
            line(px + 18, py + 4, px + 22, py + 1);
        }
    }
    else if (headType == 2)
    {
        setcolor(LIGHTCYAN);
        setfillstyle(SOLID_FILL, LIGHTCYAN);
        bar(px + 2, py - 2, px + 6, py + 3);
        bar(px + 14, py - 2, px + 18, py + 3);
    }

    setcolor(RED);
    if (dx == 1)
    {
        fillellipse(px + 14, py + 6, 2, 2);
        fillellipse(px + 14, py + 14, 2, 2);
    }
    else if (dx == -1)
    {
        fillellipse(px + 6, py + 6, 2, 2);
        fillellipse(px + 6, py + 14, 2, 2);
    }
    else if (dy == -1)
    {
        fillellipse(px + 6, py + 6, 2, 2);
        fillellipse(px + 14, py + 6, 2, 2);
    }
    else
    {
        fillellipse(px + 6, py + 14, 2, 2);
        fillellipse(px + 14, py + 14, 2, 2);
    }

    if (nearFood || (tick % 20 < 6))
    {
        setcolor(LIGHTRED);
        int cx = px + 10, cy = py + 10;
        int tx = cx + dx * 14, ty = cy + dy * 14;
        line(cx + dx * 8, cy + dy * 8, tx, ty);
        if (dx != 0)
        {
            line(tx, ty, tx + dx * 3, ty - 3);
            line(tx, ty, tx + dx * 3, ty + 3);
        }
        else
        {
            line(tx, ty, tx - 3, ty + dy * 3);
            line(tx, ty, tx + 3, ty + dy * 3);
        }
    }
}

bool isLaserCell(LaserWall walls[], int wCount, int cx, int cy)
{
    for (int i = 0; i < wCount; i++)
    {
        for (int k = 0; k < walls[i].len; k++)
        {
            int wx = walls[i].x + (walls[i].horiz ? k : 0);
            int wy = walls[i].y + (walls[i].horiz ? 0 : k);
            if (wx == cx && wy == cy)
                return true;
        }
    }
    return false;
}

void relocateLasers(LaserWall walls[], int wCount, int cols, int rows, int s1X[], int s1Y[], int s1Len, int s2X[], int s2Y[], int s2Len, int twoPlayers)
{
    for (int i = 0; i < wCount; i++)
    {
        for (int tries = 0; tries < 50; tries++)
        {
            int horiz = rand() % 2;
            int len = 4 + rand() % 2;
            int x = 2 + rand() % (cols - (horiz ? len + 3 : 4));
            int y = 2 + rand() % (rows - (horiz ? 4 : len + 3));

            bool safe = true;
            for (int k = 0; k < len; k++)
            {
                int wx = x + (horiz ? k : 0);
                int wy = y + (horiz ? 0 : k);
                if (wy == 6 && wx >= 2 && wx <= 12)
                    safe = false;
                if (twoPlayers && wy == 12 && wx >= 17 && wx <= 27)
                    safe = false;

                for (int s = 0; s < s1Len; s++)
                {
                    if (abs(s1X[s] - wx) <= 2 && abs(s1Y[s] - wy) <= 2)
                        safe = false;
                }
                if (twoPlayers)
                {
                    for (int s = 0; s < s2Len; s++)
                    {
                        if (abs(s2X[s] - wx) <= 2 && abs(s2Y[s] - wy) <= 2)
                            safe = false;
                    }
                }
            }
            if (safe)
            {
                walls[i].x = x;
                walls[i].y = y;
                walls[i].len = len;
                walls[i].horiz = horiz;
                break;
            }
        }
    }
}

int main()
{
    initwindow(640, 480, "Maked by DenisLikeGPT - Cyber Snake", 0, 0, true);

    const int COLS = 30;
    const int ROWS = 18;
    const int CELL = 20;
    const int OFF_X = 20;
    const int OFF_Y = 95;

    int s1X[600], s1Y[600], s1Len = 5, d1X = 1, d1Y = 0, nd1X = 1, nd1Y = 0;
    int s2X[600], s2Y[600], s2Len = 5, d2X = -1, d2Y = 0, nd2X = -1, nd2Y = 0;

    LaserWall walls[3];
    int laserSafeTimer = 0;
    int laserMoveTimer = 260;

    int foodX = 15, foodY = 9;
    int bonusX = -1, bonusY = -1, bonusType = 0, bonusTimer = 0;

    int portal1X = 4, portal1Y = 2;
    int portal2X = 25, portal2Y = 15;
    int portalTimer = 360;

    int botX = 15, botY = 1, botDX = 1, botDY = 0, botDeadTimer = 0;
    int shotActive = 0, shotX = 0, shotY = 0, shotDX = 0, shotDY = 0;
    int bossTimer = 0, bossRow = 5, bossCol = 15, nextBossScore = 300;

    int score1 = 0, score2 = 0;
    int combo1 = 1, comboTimer1 = 0;
    int slow1 = 0, ghost1 = 0, magnet1 = 0, invert1 = 0;
    int slow2 = 0, ghost2 = 0;

    int difficulty = 1;
    int twoPlayers = 0;
    int skinId = 0;
    int headId = 0;
    int lasersOn = 1;
    int wallsSolid = 1;
    int soundOn = 1;
    int gameState = 0;
    int tick = 0;

    char floatText[32] = "";
    int floatX = 0, floatY = 0, floatTimer = 0;
    char winReason[48] = "";

    char achText[48] = "";
    int achTimer = 0;
    bool achLen = false, achCombo = false, achBot = false;

    const int MAX_P = 60;
    Particle parts[MAX_P];
    for (int i = 0; i < MAX_P; i++)
        parts[i].life = 0;

    char playerName[16] = "ƒ≈Õ»—";
    int nameInput = 0;
    char nameBuf[16] = "";

    int lbOpen = 0;
    int lbTab = 1;

    LeaderEntry board[4][5];
    loadLeaderboard(board);

    bool upP = false, downP = false, leftP = false, rightP = false, enterP = false;
    bool lP = false, mP = false, tP = false, nP = false, pP = false, cP = false, bP = false, hP = false, spP = false;

    while (true)
    {
        if (nameInput)
        {
            while (kbhit())
            {
                int ch = getch(1);
                unsigned char uch = (unsigned char)ch;
                if (ch == 27)
                {
                    nameInput = 0;
                    break;
                }
                else if (ch == 13)
                {
                    if (strlen(nameBuf) > 0)
                        snprintf(playerName, sizeof(playerName), "%s", nameBuf);
                    nameInput = 0;
                    playTone(1000, 40, soundOn);
                    break;
                }
                else if (ch == 8)
                {
                    int l = (int)strlen(nameBuf);
                    if (l > 0)
                        nameBuf[l - 1] = '\0';
                }
                else if (uch >= 32 && uch != 127)
                {
                    int l = (int)strlen(nameBuf);
                    if (l < 12)
                    {
                        nameBuf[l] = (char)uch;
                        nameBuf[l + 1] = '\0';
                    }
                }
            }
        }
        else
        {
            while (kbhit())
                getch(1);
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            {
                if (lbOpen)
                    lbOpen = 0;
                else if (gameState == 1)
                    gameState = 0;
                else
                    break;
            }
        }

        if (!nameInput)
        {
            if (GetAsyncKeyState('M') & 0x8000)
            {
                if (!mP)
                {
                    soundOn = !soundOn;
                    playTone(800, 25, soundOn);
                    mP = true;
                }
            }
            else
                mP = false;

            if ((GetAsyncKeyState('L') & 0x8000) && gameState != 1)
            {
                if (!lP)
                {
                    lbOpen = !lbOpen;
                    lbTab = difficulty;
                    playTone(850, 25, soundOn);
                    lP = true;
                }
            }
            else
                lP = false;
            if (gameState == 0 && !lbOpen)
            {
                if (GetAsyncKeyState('N') & 0x8000)
                {
                    if (!nP)
                    {
                        nameInput = 1;
                        nameBuf[0] = '\0';
                        playTone(900, 25, soundOn);
                        nP = true;
                    }
                }
                else
                    nP = false;
                if (GetAsyncKeyState('T') & 0x8000)
                {
                    if (!tP)
                    {
                        wallsSolid = !wallsSolid;
                        playTone(750, 25, soundOn);
                        tP = true;
                    }
                }
                else
                    tP = false;
                if (GetAsyncKeyState('P') & 0x8000)
                {
                    if (!pP)
                    {
                        twoPlayers = !twoPlayers;
                        playTone(750, 25, soundOn);
                        pP = true;
                    }
                }
                else
                    pP = false;
                if (GetAsyncKeyState('C') & 0x8000)
                {
                    if (!cP)
                    {
                        skinId = (skinId + 1) % 4;
                        playTone(750, 25, soundOn);
                        cP = true;
                    }
                }
                else
                    cP = false;
                if (GetAsyncKeyState('H') & 0x8000)
                {
                    if (!hP)
                    {
                        headId = (headId + 1) % 3;
                        playTone(750, 25, soundOn);
                        hP = true;
                    }
                }
                else
                    hP = false;
                if (GetAsyncKeyState('B') & 0x8000)
                {
                    if (!bP)
                    {
                        lasersOn = !lasersOn;
                        playTone(750, 25, soundOn);
                        bP = true;
                    }
                }
                else
                    bP = false;
            }
        }
        if (lbOpen)
        {
            if ((GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000))
            {
                if (!leftP)
                {
                    lbTab = (lbTab + 3) % 4;
                    leftP = true;
                }
            }
            else
                leftP = false;
            if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000))
            {
                if (!rightP)
                {
                    lbTab = (lbTab + 1) % 4;
                    rightP = true;
                }
            }
            else
                rightP = false;
        }
        else if (gameState == 0 && !nameInput)
        {
            if ((GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000))
            {
                if (!upP)
                {
                    difficulty = (difficulty + 3) % 4;
                    playTone(650, 20, soundOn);
                    upP = true;
                }
            }
            else
                upP = false;
            if ((GetAsyncKeyState(VK_DOWN) & 0x8000) || (GetAsyncKeyState('S') & 0x8000))
            {
                if (!downP)
                {
                    difficulty = (difficulty + 1) % 4;
                    playTone(650, 20, soundOn);
                    downP = true;
                }
            }
            else
                downP = false;
            if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
                if (!enterP)
                {
                    s1Len = 5;
                    for (int i = 0; i < s1Len; i++)
                    {
                        s1X[i] = 8 - i;
                        s1Y[i] = 6;
                    }
                    d1X = 1;
                    d1Y = 0;
                    nd1X = 1;
                    nd1Y = 0;
                    s2Len = 5;
                    for (int i = 0; i < s2Len; i++)
                    {
                        s2X[i] = 21 + i;
                        s2Y[i] = 12;
                    }
                    d2X = -1;
                    d2Y = 0;
                    nd2X = -1;
                    nd2Y = 0;
                    relocateLasers(walls, 3, COLS, ROWS, s1X, s1Y, s1Len, s2X, s2Y, s2Len, twoPlayers);
                    laserSafeTimer = 165;
                    laserMoveTimer = 260;
                    score1 = 0;
                    score2 = 0;
                    combo1 = 1;
                    comboTimer1 = 0;
                    slow1 = 0;
                    ghost1 = 0;
                    magnet1 = 0;
                    invert1 = 0;
                    slow2 = 0;
                    ghost2 = 0;
                    bonusX = -1;
                    floatTimer = 0;
                    shotActive = 0;
                    bossTimer = 0;
                    nextBossScore = 300;
                    achLen = false;
                    achCombo = false;
                    achBot = false;
                    achTimer = 0;
                    portalTimer = 360;
                    botX = 15;
                    botY = 1;
                    botDX = 1;
                    botDY = 0;
                    botDeadTimer = 0;
                    foodX = 15;
                    foodY = 9;
                    gameState = 1;
                    playTone(950, 45, soundOn);
                    enterP = true;
                }
            }
            else
                enterP = false;
        }
        else if (gameState == 1)
        {
            int up1 = (GetAsyncKeyState('W') & 0x8000) || (!twoPlayers && (GetAsyncKeyState(VK_UP) & 0x8000));
            int dn1 = (GetAsyncKeyState('S') & 0x8000) || (!twoPlayers && (GetAsyncKeyState(VK_DOWN) & 0x8000));
            int lt1 = (GetAsyncKeyState('A') & 0x8000) || (!twoPlayers && (GetAsyncKeyState(VK_LEFT) & 0x8000));
            int rt1 = (GetAsyncKeyState('D') & 0x8000) || (!twoPlayers && (GetAsyncKeyState(VK_RIGHT) & 0x8000));
            if (invert1 > 0)
            {
                int tu = up1;
                up1 = dn1;
                dn1 = tu;
                int tl = lt1;
                lt1 = rt1;
                rt1 = tl;
            }
            if (up1 && d1Y != 1)
            {
                nd1X = 0;
                nd1Y = -1;
            }
            else if (dn1 && d1Y != -1)
            {
                nd1X = 0;
                nd1Y = 1;
            }
            else if (lt1 && d1X != 1)
            {
                nd1X = -1;
                nd1Y = 0;
            }
            else if (rt1 && d1X != -1)
            {
                nd1X = 1;
                nd1Y = 0;
            }
            if (twoPlayers)
            {
                if ((GetAsyncKeyState(VK_UP) & 0x8000) && d2Y != 1)
                {
                    nd2X = 0;
                    nd2Y = -1;
                }
                else if ((GetAsyncKeyState(VK_DOWN) & 0x8000) && d2Y != -1)
                {
                    nd2X = 0;
                    nd2Y = 1;
                }
                else if ((GetAsyncKeyState(VK_LEFT) & 0x8000) && d2X != 1)
                {
                    nd2X = -1;
                    nd2Y = 0;
                }
                else if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) && d2X != -1)
                {
                    nd2X = 1;
                    nd2Y = 0;
                }
            }
            if (GetAsyncKeyState(VK_SPACE) & 0x8000)
            {
                if (!spP && !shotActive && s1Len > 4)
                {
                    s1Len -= 2;
                    shotActive = 1;
                    shotX = s1X[0] + d1X;
                    shotY = s1Y[0] + d1Y;
                    shotDX = d1X;
                    shotDY = d1Y;
                    snprintf(floatText, sizeof(floatText), "¬€—“–≈À (-2)!");
                    floatX = OFF_X + s1X[0] * CELL;
                    floatY = OFF_Y + s1Y[0] * CELL - 12;
                    floatTimer = 18;
                    playTone(1400, 25, soundOn);
                    spP = true;
                }
            }
            else
                spP = false;
            if (shotActive)
            {
                shotX += shotDX;
                shotY += shotDY;
                if (shotX < 0 || shotX >= COLS || shotY < 0 || shotY >= ROWS)
                {
                    shotActive = 0;
                }
                else if (botDeadTimer == 0 && abs(shotX - botX) <= 1 && abs(shotY - botY) <= 1)
                {
                    botDeadTimer = 300;
                    shotActive = 0;
                    score1 += 75;
                    spawnSparks(parts, MAX_P, OFF_X + botX * CELL + 10, OFF_Y + botY * CELL + 10, LIGHTRED);
                    snprintf(floatText, sizeof(floatText), "¡Œ“ ”Õ»◊“Œ∆≈Õ +75!");
                    floatX = OFF_X + botX * CELL;
                    floatY = OFF_Y + botY * CELL - 12;
                    floatTimer = 25;
                    playTone(500, 50, soundOn);
                    if (!achBot)
                    {
                        achBot = true;
                        snprintf(achText, sizeof(achText), "ƒŒ—“»∆≈Õ»≈: Œ’Œ“Õ»  Õ¿ ¿Õ“»¬»–”—!");
                        achTimer = 90;
                    }
                }
            }
            if (comboTimer1 > 0)
            {
                comboTimer1--;
                if (comboTimer1 == 0)
                    combo1 = 1;
            }
            if (slow1 > 0)
                slow1--;
            if (ghost1 > 0)
                ghost1--;
            if (magnet1 > 0)
                magnet1--;
            if (invert1 > 0)
                invert1--;
            if (slow2 > 0)
                slow2--;
            if (ghost2 > 0)
                ghost2--;
            if (floatTimer > 0)
                floatTimer--;
            if (achTimer > 0)
                achTimer--;
            int laserActive = 0;
            if (lasersOn)
            {
                if (laserSafeTimer > 0)
                {
                    laserSafeTimer--;
                    laserActive = 0;
                }
                else
                {
                    laserActive = 1;
                    laserMoveTimer--;
                    if (laserMoveTimer <= 0)
                    {
                        relocateLasers(walls, 3, COLS, ROWS, s1X, s1Y, s1Len, s2X, s2Y, s2Len, twoPlayers);
                        laserMoveTimer = 260;
                        playTone(950, 20, soundOn);
                    }
                }
            }
            if (!twoPlayers && score1 >= nextBossScore && bossTimer == 0)
            {
                bossTimer = 110;
                bossRow = 3 + rand() % (ROWS - 6);
                bossCol = 4 + rand() % (COLS - 8);
                nextBossScore += 300;
                playTone(300, 60, soundOn);
            }
            if (bossTimer > 0)
            {
                bossTimer--;
                if (bossTimer == 25)
                    playTone(220, 80, soundOn);
                if (bossTimer > 0 && bossTimer <= 25 && ghost1 == 0)
                {
                    if (s1Y[0] == bossRow || s1X[0] == bossCol)
                    {
                        gameState = 2;
                        snprintf(winReason, sizeof(winReason), "œŒ–¿∆≈Õ ¡–¿ÕƒÃ¿”›–ŒÃ!");
                        submitScore(board, difficulty, playerName, score1);
                        playTone(180, 180, soundOn);
                    }
                }
            }
            portalTimer--;
            if (portalTimer <= 0)
            {
                portal1X = 2 + rand() % 11;
                portal1Y = 2 + rand() % 14;
                portal2X = 17 + rand() % 11;
                portal2Y = 2 + rand() % 14;
                portalTimer = 360;
                playTone(1100, 20, soundOn);
            }
            if (botDeadTimer > 0)
            {
                botDeadTimer--;
            }
            else if (tick % 6 == 0)
            {
                botX += botDX;
                botY += botDY;
                if (botX <= 1 || botX >= COLS - 2)
                    botDX = -botDX;
                if (rand() % 8 == 0)
                {
                    int r = rand() % 4;
                    botDX = (r == 0) ? 1 : (r == 1 ? -1 : 0);
                    botDY = (r == 2) ? 1 : (r == 3 ? -1 : 0);
                }
                if (botX < 1)
                    botX = 1;
                if (botX >= COLS - 1)
                    botX = COLS - 2;
                if (botY < 1)
                    botY = 1;
                if (botY >= ROWS - 1)
                    botY = ROWS - 2;
                if (ghost1 == 0 && gameState == 1)
                {
                    if (s1X[0] == botX && s1Y[0] == botY)
                    {
                        gameState = 2;
                        snprintf(winReason, sizeof(winReason), twoPlayers ? "»√–Œ  2 œŒ¡≈ƒ»À (¡Œ“)!" : "œŒ…Ã¿Õ ¿Õ“»¬»–”—ŒÃ!");
                        if (!twoPlayers)
                            submitScore(board, difficulty, playerName, score1);
                        playTone(180, 180, soundOn);
                    }
                    else
                    {
                        for (int k = 1; k < s1Len; k++)
                        {
                            if (s1X[k] == botX && s1Y[k] == botY)
                            {
                                s1Len = k;
                                snprintf(floatText, sizeof(floatText), "Œ“ ”—»À ’¬Œ—“!");
                                floatX = OFF_X + botX * CELL;
                                floatY = OFF_Y + botY * CELL - 12;
                                floatTimer = 25;
                                playTone(350, 40, soundOn);
                                break;
                            }
                        }
                    }
                }
            }
            int dashActive = (GetAsyncKeyState(VK_SHIFT) & 0x8000) ? 1 : 0;
            int baseStep = (difficulty == 0) ? 5 : ((difficulty == 1) ? 4 : ((difficulty == 2) ? 3 : 2));
            int step1 = baseStep + (slow1 > 0 ? 2 : 0);
            if (dashActive && step1 > 1)
                step1 = 1;
            int step2 = baseStep + (slow2 > 0 ? 2 : 0);
            if (magnet1 > 0 && tick % 4 == 0)
            {
                if (abs(foodX - s1X[0]) <= 5 && abs(foodY - s1Y[0]) <= 5)
                {
                    if (foodX < s1X[0])
                        foodX++;
                    else if (foodX > s1X[0])
                        foodX--;
                    if (foodY < s1Y[0])
                        foodY++;
                    else if (foodY > s1Y[0])
                        foodY--;
                }
            }
            if (gameState == 1 && tick % step1 == 0)
            {
                d1X = nd1X;
                d1Y = nd1Y;
                int nx = s1X[0] + d1X;
                int ny = s1Y[0] + d1Y;
                if (wallsSolid && ghost1 == 0)
                {
                    if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS)
                    {
                        gameState = 2;
                        snprintf(winReason, sizeof(winReason), twoPlayers ? "œŒ¡≈ƒ»À »√–Œ  2!" : "¬–≈«¿À—ﬂ ¬ —“≈Õ”!");
                        if (!twoPlayers)
                            submitScore(board, difficulty, playerName, score1);
                        playTone(200, 180, soundOn);
                    }
                }
                if (nx < 0)
                    nx = COLS - 1;
                if (nx >= COLS)
                    nx = 0;
                if (ny < 0)
                    ny = ROWS - 1;
                if (ny >= ROWS)
                    ny = 0;
                if (gameState == 1)
                {
                    if (nx == portal1X && ny == portal1Y)
                    {
                        nx = portal2X + d1X;
                        ny = portal2Y + d1Y;
                        playTone(1300, 25, soundOn);
                    }
                    else if (nx == portal2X && ny == portal2Y)
                    {
                        nx = portal1X + d1X;
                        ny = portal1Y + d1Y;
                        playTone(1300, 25, soundOn);
                    }
                    if (nx < 0)
                        nx = COLS - 1;
                    if (nx >= COLS)
                        nx = 0;
                    if (ny < 0)
                        ny = ROWS - 1;
                    if (ny >= ROWS)
                        ny = 0;
                    if (laserActive && ghost1 == 0 && isLaserCell(walls, 3, nx, ny))
                    {
                        gameState = 2;
                        snprintf(winReason, sizeof(winReason), twoPlayers ? "œŒ¡≈ƒ»À »√–Œ  2 (À¿«≈–)!" : "—√Œ–≈À ¬ À¿«≈–≈!");
                        if (!twoPlayers)
                            submitScore(board, difficulty, playerName, score1);
                        playTone(200, 180, soundOn);
                    }
                    if (gameState == 1 && ghost1 == 0)
                    {
                        for (int i = 0; i < s1Len; i++)
                        {
                            if (s1X[i] == nx && s1Y[i] == ny)
                            {
                                gameState = 2;
                                snprintf(winReason, sizeof(winReason), twoPlayers ? "œŒ¡≈ƒ»À »√–Œ  2!" : "” ”—»À —≈¡ﬂ!");
                                if (!twoPlayers)
                                    submitScore(board, difficulty, playerName, score1);
                                playTone(200, 180, soundOn);
                                break;
                            }
                        }
                        if (twoPlayers && gameState == 1)
                        {
                            for (int i = 0; i < s2Len; i++)
                            {
                                if (s2X[i] == nx && s2Y[i] == ny)
                                {
                                    gameState = 2;
                                    snprintf(winReason, sizeof(winReason), "œŒ¡≈ƒ»À »√–Œ  2!");
                                    playTone(200, 180, soundOn);
                                    break;
                                }
                            }
                        }
                    }
                }
                if (gameState == 1)
                {
                    int ate = 0;
                    int dashMult = dashActive ? 2 : 1;
                    if (nx == foodX && ny == foodY)
                    {
                        ate = 1;
                        if (comboTimer1 > 0 && combo1 < 3)
                            combo1++;
                        else
                            combo1 = 1;
                        comboTimer1 = 130;
                        int gain = (difficulty + 1) * 10 * combo1 * dashMult;
                        score1 += gain;
                        snprintf(floatText, sizeof(floatText), "+%d (x%d)", gain, combo1 * dashMult);
                        floatX = OFF_X + nx * CELL;
                        floatY = OFF_Y + ny * CELL - 12;
                        floatTimer = 22;
                        spawnSparks(parts, MAX_P, OFF_X + nx * CELL + 10, OFF_Y + ny * CELL + 10, YELLOW);
                        playTone(850 + combo1 * 120, 25, soundOn);
                        foodX = rand() % COLS;
                        foodY = rand() % ROWS;
                        if (bonusX == -1 && rand() % 2 == 0)
                        {
                            bonusX = rand() % COLS;
                            bonusY = rand() % ROWS;
                            bonusType = (rand() % 6) + 1;
                            bonusTimer = 220;
                        }
                        if (combo1 == 3 && !achCombo)
                        {
                            achCombo = true;
                            snprintf(achText, sizeof(achText), "ƒŒ—“»∆≈Õ»≈: Ã¿—“≈–  ŒÃ¡Œ x3!");
                            achTimer = 90;
                        }
                    }
                    else if (bonusX != -1 && nx == bonusX && ny == bonusY)
                    {
                        int gx = OFF_X + nx * CELL + 10, gy = OFF_Y + ny * CELL + 10;
                        if (bonusType == 1)
                        {
                            int gain = (difficulty + 1) * 50 * combo1 * dashMult;
                            score1 += gain;
                            snprintf(floatText, sizeof(floatText), "«ŒÀŒ“Œ +%d!", gain);
                            spawnSparks(parts, MAX_P, gx, gy, YELLOW);
                            playTone(1250, 45, soundOn);
                        }
                        else if (bonusType == 2)
                        {
                            slow1 = 150;
                            score1 += 15 * dashMult;
                            snprintf(floatText, sizeof(floatText), "«¿Ã≈ƒÀ≈Õ»≈!");
                            spawnSparks(parts, MAX_P, gx, gy, LIGHTCYAN);
                            playTone(600, 45, soundOn);
                        }
                        else if (bonusType == 3)
                        {
                            s1Len = (s1Len > 6) ? (s1Len - 4) : 3;
                            score1 += 20 * dashMult;
                            snprintf(floatText, sizeof(floatText), "ÕŒ∆Õ»÷€ -4!");
                            spawnSparks(parts, MAX_P, gx, gy, LIGHTGREEN);
                            playTone(1000, 35, soundOn);
                        }
                        else if (bonusType == 4)
                        {
                            ghost1 = 160;
                            score1 += 25 * dashMult;
                            snprintf(floatText, sizeof(floatText), "œ–»«–¿  5Ò!");
                            spawnSparks(parts, MAX_P, gx, gy, LIGHTMAGENTA);
                            playTone(1150, 45, soundOn);
                        }
                        else if (bonusType == 5)
                        {
                            magnet1 = 180;
                            score1 += 25 * dashMult;
                            snprintf(floatText, sizeof(floatText), "Ã¿√Õ»“ 6Ò!");
                            spawnSparks(parts, MAX_P, gx, gy, LIGHTBLUE);
                            playTone(1100, 40, soundOn);
                        }
                        else
                        {
                            invert1 = 150;
                            score1 += 100 * dashMult;
                            snprintf(floatText, sizeof(floatText), "¬»–”— +100!");
                            spawnSparks(parts, MAX_P, gx, gy, MAGENTA);
                            playTone(400, 50, soundOn);
                        }
                        floatX = gx - 10;
                        floatY = gy - 20;
                        floatTimer = 26;
                        bonusX = -1;
                    }
                    if (ate && s1Len < 590)
                    {
                        s1Len++;
                        if (s1Len >= 20 && !achLen)
                        {
                            achLen = true;
                            snprintf(achText, sizeof(achText), "ƒŒ—“»∆≈Õ»≈: Ã≈√¿-«Ã≈ﬂ (ƒÀ»Õ¿ 20)!");
                            achTimer = 90;
                        }
                    }
                    for (int i = s1Len - 1; i > 0; i--)
                    {
                        s1X[i] = s1X[i - 1];
                        s1Y[i] = s1Y[i - 1];
                    }
                    s1X[0] = nx;
                    s1Y[0] = ny;
                }
            }
            if (twoPlayers && gameState == 1 && tick % step2 == 0)
            {
                d2X = nd2X;
                d2Y = nd2Y;
                int nx = s2X[0] + d2X;
                int ny = s2Y[0] + d2Y;
                if (wallsSolid && ghost2 == 0)
                {
                    if (nx < 0 || nx >= COLS || ny < 0 || ny >= ROWS)
                    {
                        gameState = 2;
                        snprintf(winReason, sizeof(winReason), "œŒ¡≈ƒ»À %s!", playerName);
                        playTone(200, 180, soundOn);
                    }
                }
                if (nx < 0)
                    nx = COLS - 1;
                if (nx >= COLS)
                    nx = 0;
                if (ny < 0)
                    ny = ROWS - 1;
                if (ny >= ROWS)
                    ny = 0;
                if (gameState == 1)
                {
                    if (nx == portal1X && ny == portal1Y)
                    {
                        nx = portal2X + d2X;
                        ny = portal2Y + d2Y;
                        playTone(1300, 25, soundOn);
                    }
                    else if (nx == portal2X && ny == portal2Y)
                    {
                        nx = portal1X + d2X;
                        ny = portal1Y + d2Y;
                        playTone(1300, 25, soundOn);
                    }
                    if (nx < 0)
                        nx = COLS - 1;
                    if (nx >= COLS)
                        nx = 0;
                    if (ny < 0)
                        ny = ROWS - 1;
                    if (ny >= ROWS)
                        ny = 0;
                    if (laserActive && ghost2 == 0 && isLaserCell(walls, 3, nx, ny))
                    {
                        gameState = 2;
                        snprintf(winReason, sizeof(winReason), "œŒ¡≈ƒ»À %s (À¿«≈–)!", playerName);
                        playTone(200, 180, soundOn);
                    }
                    if (gameState == 1 && ghost2 == 0)
                    {
                        for (int i = 0; i < s2Len; i++)
                        {
                            if (s2X[i] == nx && s2Y[i] == ny)
                            {
                                gameState = 2;
                                snprintf(winReason, sizeof(winReason), "œŒ¡≈ƒ»À %s!", playerName);
                                playTone(200, 180, soundOn);
                                break;
                            }
                        }
                        for (int i = 0; i < s1Len && gameState == 1; i++)
                        {
                            if (s1X[i] == nx && s1Y[i] == ny)
                            {
                                gameState = 2;
                                snprintf(winReason, sizeof(winReason), "œŒ¡≈ƒ»À %s!", playerName);
                                playTone(200, 180, soundOn);
                                break;
                            }
                        }
                    }
                }
                if (gameState == 1)
                {
                    int ate = 0;
                    if (nx == foodX && ny == foodY)
                    {
                        ate = 1;
                        score2 += (difficulty + 1) * 10;
                        spawnSparks(parts, MAX_P, OFF_X + nx * CELL + 10, OFF_Y + ny * CELL + 10, LIGHTCYAN);
                        playTone(900, 25, soundOn);
                        foodX = rand() % COLS;
                        foodY = rand() % ROWS;
                    }
                    else if (bonusX != -1 && nx == bonusX && ny == bonusY)
                    {
                        if (bonusType == 1)
                            score2 += (difficulty + 1) * 50;
                        else if (bonusType == 2)
                        {
                            slow2 = 150;
                            score2 += 15;
                        }
                        else if (bonusType == 3)
                        {
                            s2Len = (s2Len > 6) ? (s2Len - 4) : 3;
                            score2 += 20;
                        }
                        else if (bonusType == 4)
                        {
                            ghost2 = 160;
                            score2 += 25;
                        }
                        else
                            score2 += 50;
                        bonusX = -1;
                        playTone(1150, 35, soundOn);
                    }
                    if (ate && s2Len < 590)
                        s2Len++;
                    for (int i = s2Len - 1; i > 0; i--)
                    {
                        s2X[i] = s2X[i - 1];
                        s2Y[i] = s2Y[i - 1];
                    }
                    s2X[0] = nx;
                    s2Y[0] = ny;
                }
            }
            if (bonusX != -1)
            {
                bonusTimer--;
                if (bonusTimer <= 0)
                    bonusX = -1;
            }
        }
        else if (gameState == 2 && !lbOpen)
        {
            if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
                if (!enterP)
                {
                    gameState = 0;
                    enterP = true;
                }
            }
            else
                enterP = false;
        }
        for (int i = 0; i < MAX_P; i++)
        {
            if (parts[i].life > 0)
            {
                parts[i].x += parts[i].vx;
                parts[i].y += parts[i].vy;
                parts[i].life--;
            }
        }
        setbkcolor(BLACK);
        cleardevice();
        setcolor(GREEN);
        rectangle(8, 8, 632, 472);
        setcolor(YELLOW);
        rectangle(12, 12, 628, 468);
        setcolor(GREEN);
        setfillstyle(SOLID_FILL, GREEN);
        bar(145, 18, 495, 46);
        setcolor(YELLOW);
        rectangle(145, 18, 495, 46);
        setcolor(BLACK);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        outtextxy(168, 24, " »¡≈–-«Ã≈… ¿ 8-¡»“");
        char hud[110];
        if (twoPlayers)
        {
            snprintf(hud, sizeof(hud), "%s:%d  |  »√–Œ  2:%d  |  [M]«¬” :%s", playerName, score1, score2, soundOn ? "¬ À" : "¬€ À");
        }
        else
        {
            snprintf(hud, sizeof(hud), "%s:%d  “Œœ:%d   ŒÃ¡Œ:x%d  [SPACE]¬€—“–≈À  [SHIFT]–€¬Œ ", playerName, score1, board[difficulty][0].score, combo1);
        }
        setcolor(LIGHTCYAN);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(24, 58, hud);
        char buffHud[110] = "";
        if (lasersOn && laserSafeTimer > 0 && gameState == 1)
        {
            char t[32];
            snprintf(t, sizeof(t), "À¿«≈–€ ◊≈–≈«:%dÒ ", (laserSafeTimer + 32) / 33);
            strcat(buffHud, t);
        }
        if (ghost1 > 0)
        {
            char t[24];
            snprintf(t, sizeof(t), "œ–»«–¿ :%dÒ ", (ghost1 + 29) / 30);
            strcat(buffHud, t);
        }
        if (magnet1 > 0)
        {
            char t[24];
            snprintf(t, sizeof(t), "Ã¿√Õ»“:%dÒ ", (magnet1 + 29) / 30);
            strcat(buffHud, t);
        }
        if (slow1 > 0)
        {
            char t[24];
            snprintf(t, sizeof(t), "À≈ƒ:%dÒ ", (slow1 + 29) / 30);
            strcat(buffHud, t);
        }
        if (invert1 > 0)
        {
            char t[24];
            snprintf(t, sizeof(t), "»Õ¬≈–—»ﬂ:%dÒ", (invert1 + 29) / 30);
            strcat(buffHud, t);
        }
        if (strlen(buffHud) > 0)
        {
            setcolor(LIGHTMAGENTA);
            outtextxy(24, 74, buffHud);
        }
        setcolor(wallsSolid ? RED : LIGHTGREEN);
        rectangle(OFF_X - 2, OFF_Y - 2, OFF_X + COLS * CELL + 2, OFF_Y + ROWS * CELL + 2);
        setcolor(DARKGRAY);
        for (int x = 1; x < COLS; x++)
            line(OFF_X + x * CELL, OFF_Y, OFF_X + x * CELL, OFF_Y + ROWS * CELL);
        for (int y = 1; y < ROWS; y++)
            line(OFF_X, OFF_Y + y * CELL, OFF_X + COLS * CELL, OFF_Y + y * CELL);
        if (lasersOn && gameState >= 1)
        {
            bool warnBlink = (laserSafeTimer > 0 && laserSafeTimer <= 45 && (tick % 4 < 2)) || (laserSafeTimer == 0 && laserMoveTimer <= 45 && (tick % 4 < 2));
            int lCol = (laserSafeTimer == 0) ? (warnBlink ? YELLOW : LIGHTRED) : (warnBlink ? YELLOW : DARKGRAY);
            setcolor(lCol);
            setfillstyle(SOLID_FILL, lCol);
            for (int w = 0; w < 3; w++)
            {
                if (walls[w].horiz)
                {
                    bar(OFF_X + walls[w].x * CELL, OFF_Y + walls[w].y * CELL + 6, OFF_X + (walls[w].x + walls[w].len) * CELL, OFF_Y + walls[w].y * CELL + 14);
                }
                else
                {
                    bar(OFF_X + walls[w].x * CELL + 6, OFF_Y + walls[w].y * CELL, OFF_X + walls[w].x * CELL + 14, OFF_Y + (walls[w].y + walls[w].len) * CELL);
                }
            }
        }
        if (bossTimer > 0)
        {
            int ry = OFF_Y + bossRow * CELL + 10;
            int cx = OFF_X + bossCol * CELL + 10;
            if (bossTimer > 25)
            {
                setcolor(YELLOW);
                setlinestyle(DASHED_LINE, 0, 1);
                line(OFF_X, ry, OFF_X + COLS * CELL, ry);
                line(cx, OFF_Y, cx, OFF_Y + ROWS * CELL);
                setlinestyle(SOLID_LINE, 0, 1);
                outtextxy(OFF_X + 10, ry - 14, "¡Œ——: ¡–¿ÕƒÃ¿”›–!");
            }
            else
            {
                setcolor(LIGHTRED);
                setfillstyle(SOLID_FILL, LIGHTRED);
                bar(OFF_X, ry - 7, OFF_X + COLS * CELL, ry + 7);
                bar(cx - 7, OFF_Y, cx + 7, OFF_Y + ROWS * CELL);
            }
        }
        if (portalTimer > 45 || (tick % 4 < 2))
        {
            setcolor(LIGHTBLUE);
            circle(OFF_X + portal1X * CELL + 10, OFF_Y + portal1Y * CELL + 10, 8 - (tick % 3));
            circle(OFF_X + portal2X * CELL + 10, OFF_Y + portal2Y * CELL + 10, 8 - (tick % 3));
        }
        if (gameState >= 1)
        {
            setcolor(RED);
            setfillstyle(SOLID_FILL, RED);
            fillellipse(OFF_X + foodX * CELL + 10, OFF_Y + foodY * CELL + 10, 7, 7);
            setcolor(YELLOW);
            bar(OFF_X + foodX * CELL + 8, OFF_Y + foodY * CELL + 1, OFF_X + foodX * CELL + 12, OFF_Y + foodY * CELL + 4);
            if (bonusX != -1)
            {
                int bCols[7] = {0, YELLOW, LIGHTCYAN, LIGHTGREEN, LIGHTMAGENTA, LIGHTBLUE, MAGENTA};
                const char *bTags[7] = {"", "$", "S", "X", "G", "M", "?"};
                setcolor(bCols[bonusType]);
                setfillstyle(SOLID_FILL, bCols[bonusType]);
                bar(OFF_X + bonusX * CELL + 2, OFF_Y + bonusY * CELL + 2, OFF_X + bonusX * CELL + 18, OFF_Y + bonusY * CELL + 18);
                setcolor(bonusType == 6 ? WHITE : BLACK);
                outtextxy(OFF_X + bonusX * CELL + 7, OFF_Y + bonusY * CELL + 6, bTags[bonusType]);
            }
            if (shotActive)
            {
                setcolor(LIGHTCYAN);
                setfillstyle(SOLID_FILL, LIGHTCYAN);
                fillellipse(OFF_X + shotX * CELL + 10, OFF_Y + shotY * CELL + 10, 5, 5);
            }
            if (botDeadTimer == 0)
            {
                setcolor(LIGHTRED);
                setfillstyle(SOLID_FILL, LIGHTRED);
                int botPoly[8] = {
                    OFF_X + botX * CELL + 10, OFF_Y + botY * CELL + 2,
                    OFF_X + botX * CELL + 18, OFF_Y + botY * CELL + 10,
                    OFF_X + botX * CELL + 10, OFF_Y + botY * CELL + 18,
                    OFF_X + botX * CELL + 2, OFF_Y + botY * CELL + 10};
                fillpoly(4, botPoly);
            }
            for (int i = s1Len - 1; i >= 1; i--)
            {
                int col = getSkinColor(skinId, i, tick, ghost1, slow1);
                setcolor(col);
                setfillstyle(SOLID_FILL, col);
                bar(OFF_X + s1X[i] * CELL + 2, OFF_Y + s1Y[i] * CELL + 2, OFF_X + s1X[i] * CELL + 18, OFF_Y + s1Y[i] * CELL + 18);
            }
            int nearF = (abs(s1X[0] - foodX) <= 3 && abs(s1Y[0] - foodY) <= 3) ? 1 : 0;
            drawHead(OFF_X + s1X[0] * CELL, OFF_Y + s1Y[0] * CELL, d1X, d1Y, headId, nearF, tick);
            if (twoPlayers)
            {
                for (int i = s2Len - 1; i >= 0; i--)
                {
                    int col = (i == 0) ? YELLOW : (ghost2 > 0 ? LIGHTMAGENTA : LIGHTCYAN);
                    setcolor(col);
                    setfillstyle(SOLID_FILL, col);
                    bar(OFF_X + s2X[i] * CELL + 2, OFF_Y + s2Y[i] * CELL + 2, OFF_X + s2X[i] * CELL + 18, OFF_Y + s2Y[i] * CELL + 18);
                }
            }
        }
        for (int i = 0; i < MAX_P; i++)
        {
            if (parts[i].life > 0)
            {
                setcolor(parts[i].col);
                setfillstyle(SOLID_FILL, parts[i].col);
                bar((int)parts[i].x, (int)parts[i].y, (int)parts[i].x + 3, (int)parts[i].y + 3);
            }
        }
        if (floatTimer > 0)
        {
            setcolor(YELLOW);
            outtextxy(floatX, floatY, floatText);
        }
        if (achTimer > 0)
        {
            setcolor(GREEN);
            setfillstyle(SOLID_FILL, GREEN);
            bar(140, 436, 500, 456);
            setcolor(YELLOW);
            rectangle(140, 436, 500, 456);
            setcolor(WHITE);
            outtextxy(152, 442, achText);
        }
        if (gameState == 0 && !lbOpen)
        {
            setcolor(BLUE);
            setfillstyle(SOLID_FILL, BLUE);
            bar(95, 102, 545, 448);
            setcolor(YELLOW);
            rectangle(95, 102, 545, 448);
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
            outtextxy(215, 114, "¬€¡Œ– –≈∆»Ã¿");
            const char *diffs[4] = {"1. Ã≈ƒÀ≈ÕÕŒ (x1)", "2. ÕŒ–Ã¿À‹ÕŒ (x2)", "3. ¡€—“–Œ (x3)", "4.  »¡≈–-“”–¡Œ (x4)"};
            const char *skinNames[4] = {" À¿——» ¿", "Õ≈ŒÕ", "«ŒÀŒ“Œ", "–¿ƒ”√¿"};
            const char *headNames[3] = {"œ» —≈À‹", "ƒ–¿ ŒÕ", "–Œ¡Œ- Œ“"};
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
            for (int d = 0; d < 4; d++)
            {
                int by = 144 + d * 24;
                if (d == difficulty)
                {
                    setcolor(GREEN);
                    setfillstyle(SOLID_FILL, GREEN);
                    bar(135, by, 505, by + 19);
                    setcolor(WHITE);
                }
                else
                    setcolor(LIGHTGRAY);
                outtextxy(155, by + 5, diffs[d]);
            }
            char opt1[64], opt2[64], opt3[64], opt4[64];
            snprintf(opt1, sizeof(opt1), "[P] –≈∆»Ã: %s", twoPlayers ? "2 »√–Œ ¿ (WASD vs —“–≈À »)" : "1 »√–Œ ");
            snprintf(opt2, sizeof(opt2), "[T] —“≈Õ€: %s   [B] À¿«≈–€: %s", wallsSolid ? "—Ã≈–“‹" : "œŒ–“¿À", lasersOn ? "¬ À" : "¬€ À");
            snprintf(opt3, sizeof(opt3), "[C] — »Õ: %s   [H] √ŒÀŒ¬¿: %s", skinNames[skinId], headNames[headId]);
            snprintf(opt4, sizeof(opt4), "[N] »Ãﬂ (%s)   [L] À»ƒ≈–€   [M] «¬” ", playerName);
            setcolor(LIGHTCYAN);
            outtextxy(130, 252, opt1);
            outtextxy(130, 274, opt2);
            outtextxy(130, 296, opt3);
            outtextxy(130, 318, opt4);
            setcolor(LIGHTGREEN);
            outtextxy(125, 346, "¡ŒÕ”—€: [$]+50 [S]À≈ƒ [X]-4 [G]œ–»«–¿  [M]Ã¿√Õ»“ [?]+100");
            outtextxy(135, 366, "¬ »√–≈: [SPACE] À¿«≈– (-2 ’¬Œ—“¿) | [SHIFT] –€¬Œ  x2");
            setcolor(YELLOW);
            outtextxy(195, 404, "Õ¿∆Ã»“≈ [ENTER] ƒÀﬂ —“¿–“¿");
            if (nameInput)
            {
                setcolor(BLACK);
                setfillstyle(SOLID_FILL, BLACK);
                bar(140, 210, 500, 275);
                setcolor(LIGHTGREEN);
                rectangle(140, 210, 500, 275);
                outtextxy(155, 222, "¬¬≈ƒ»“≈ »Ãﬂ » Õ¿∆Ã»“≈ [ENTER]:");
                char nb[24];
                snprintf(nb, sizeof(nb), "%s_", nameBuf);
                setcolor(YELLOW);
                outtextxy(155, 245, nb);
            }
        }
        else if (gameState == 2 && !lbOpen)
        {
            setcolor(RED);
            setfillstyle(SOLID_FILL, RED);
            bar(140, 175, 500, 340);
            setcolor(YELLOW);
            rectangle(140, 175, 500, 340);
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
            outtextxy(215, 192, "»√–¿ Œ ŒÕ◊≈Õ¿!");
            setcolor(YELLOW);
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
            outtextxy(205, 226, winReason);
            char res[64];
            if (twoPlayers)
                snprintf(res, sizeof(res), "%s: %d  |  »√–Œ  2: %d", playerName, score1, score2);
            else
                snprintf(res, sizeof(res), "¬¿ÿ —◊≈“: %d  |  –≈ Œ–ƒ: %d", score1, board[difficulty][0].score);
            setcolor(WHITE);
            outtextxy(205, 250, res);
            outtextxy(215, 280, "[ENTER] - ¬ √À¿¬ÕŒ≈ Ã≈Õﬁ");
            outtextxy(220, 304, "[L] - “¿¡À»÷¿ À»ƒ≈–Œ¬");
        }
        if (lbOpen)
        {
            setcolor(BLUE);
            setfillstyle(SOLID_FILL, BLUE);
            bar(120, 115, 520, 415);
            setcolor(YELLOW);
            rectangle(120, 115, 520, 415);
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
            outtextxy(195, 130, "“¿¡À»÷¿ À»ƒ≈–Œ¬");
            const char *tabs[4] = {"Ã≈ƒÀ.", "ÕŒ–Ã.", "¡€—“–.", "“”–¡Œ"};
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
            for (int c = 0; c < 4; c++)
            {
                int tx = 140 + c * 92;
                setcolor(c == lbTab ? RED : DARKGRAY);
                setfillstyle(SOLID_FILL, c == lbTab ? RED : DARKGRAY);
                bar(tx, 162, tx + 82, 182);
                setcolor(WHITE);
                outtextxy(tx + 18, 168, tabs[c]);
            }
            for (int r = 0; r < 5; r++)
            {
                int ry = 198 + r * 34;
                char lineTxt[64];
                snprintf(lineTxt, sizeof(lineTxt), "#%d  %-12s  %d", r + 1, board[lbTab][r].name, board[lbTab][r].score);
                setcolor(r == 0 ? YELLOW : WHITE);
                outtextxy(160, ry + 8, lineTxt);
            }
            setcolor(LIGHTCYAN);
            outtextxy(175, 382, "[A/D] –≈∆»Ã   [L/ESC] «¿ –€“‹");
        }
        swapbuffers();
        tick++;
        delay(30);
    }
    closegraph();
    return 0;
}