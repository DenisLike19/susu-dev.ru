#include <windows.h>
#include <graphics.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cmath>

struct Entity
{
    int active;
    int type; // 0 - стопка курсовых, 1 - приказ (подкат), 2 - лужа кофе, 3 - справка (щит), 4 - энергетик
    float x;
    int y, w, h;
};

int loadBest()
{
    int best = 0;
    FILE *f = fopen("dean_record.txt", "r");
    if (f)
    {
        if (fscanf(f, "%d", &best) != 1)
            best = 0;
        fclose(f);
    }
    return best;
}

void saveBest(int best)
{
    FILE *f = fopen("dean_record.txt", "w");
    if (f)
    {
        fprintf(f, "%d", best);
        fclose(f);
    }
}

void playTone(int freq, int dur, int soundOn)
{
    if (soundOn)
        Beep(freq, dur);
}

void drawCorridor(int tick, float speed, int gameState)
{
    setbkcolor(BLUE);
    cleardevice();

    int shift = (int)(tick * (gameState == 1 ? speed * 0.5f : 1.0f)) % 200;
    for (int x = -shift; x < 680; x += 200)
    {
        // Дверь аудитории
        setcolor(LIGHTBLUE);
        setfillstyle(SOLID_FILL, DARKGRAY);
        bar(x + 25, 165, x + 90, 380);
        rectangle(x + 25, 165, x + 90, 380);

        setcolor(YELLOW);
        setfillstyle(SOLID_FILL, YELLOW);
        bar(x + 42, 180, x + 73, 195);
        setcolor(BLACK);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(x + 46, 184, "АУД");

        // Стенд расписания
        setcolor(CYAN);
        setfillstyle(SOLID_FILL, BLACK);
        bar(x + 120, 195, x + 175, 240);
        rectangle(x + 120, 195, x + 175, 240);
    }

    // Пол коридора
    setcolor(LIGHTGRAY);
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    bar(0, 380, 640, 480);
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    bar(0, 380, 640, 385);
}

void drawDean(int x, int y, int tick)
{
    int bob = ((tick / 4) % 2 == 0) ? 0 : -4;

    // Красный плащ декана
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    int robe[] = {x, y, x + 36, y, x + 30, y - 62 + bob, x + 6, y - 62 + bob};
    fillpoly(4, robe);

    // Голова
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(x + 18, y - 74 + bob, 12, 12);

    // Злые брови
    setcolor(BLACK);
    setlinestyle(SOLID_LINE, 0, 2);
    line(x + 11, y - 78 + bob, x + 18, y - 74 + bob);
    line(x + 25, y - 78 + bob, x + 18, y - 74 + bob);
    setlinestyle(SOLID_LINE, 0, 1);

    // Приказ об отчислении в руке
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(x + 34, y - 50 + bob, x + 52, y - 28 + bob);
    setcolor(RED);
    rectangle(x + 34, y - 50 + bob, x + 52, y - 28 + bob);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(x + 40, y - 43 + bob, "!");
}

void drawStudent(int x, int y, int h, int tick, int shield, int coffee)
{
    int leg = ((tick / 3) % 2 == 0) ? 5 : -5;

    if (shield > 0)
    {
        setcolor(LIGHTCYAN);
        circle(x + 14, y - h / 2, 36);
    }

    // Рюкзак
    setcolor(GREEN);
    setfillstyle(SOLID_FILL, GREEN);
    bar(x - 7, y - h + 14, x + 2, y - 14);

    // Куртка
    int bodyCol = (coffee > 0) ? YELLOW : LIGHTGREEN;
    setcolor(bodyCol);
    setfillstyle(SOLID_FILL, bodyCol);
    bar(x, y - h + 14, x + 26, y - 14);

    // Голова и красная шапка
    setcolor(LIGHTRED);
    setfillstyle(SOLID_FILL, LIGHTRED);
    fillellipse(x + 14, y - h + 6, 9, 9);

    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    bar(x + 4, y - h - 5, x + 24, y - h + 1);

    // Ноги
    setcolor(BLACK);
    setlinestyle(SOLID_LINE, 0, 3);
    line(x + 8, y - 14, x + 8 - leg, y);
    line(x + 18, y - 14, x + 18 + leg, y);
    setlinestyle(SOLID_LINE, 0, 1);
}

void drawEntities(Entity list[], int maxCount)
{
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    for (int i = 0; i < maxCount; i++)
    {
        if (!list[i].active)
            continue;
        int ex = (int)list[i].x;
        int ey = list[i].y;
        int ew = list[i].w;
        int eh = list[i].h;

        if (list[i].type == 0) // Стопка курсовых
        {
            setcolor(BROWN);
            setfillstyle(SOLID_FILL, BROWN);
            bar(ex, ey, ex + ew, ey + eh);
            setcolor(YELLOW);
            rectangle(ex, ey, ex + ew, ey + eh);
            setcolor(WHITE);
            outtextxy(ex + 4, ey + 14, "КУРС");
        }
        else if (list[i].type == 1) // Летающий приказ (подкат)
        {
            setcolor(RED);
            setfillstyle(SOLID_FILL, RED);
            bar(ex, ey, ex + ew, ey + eh);
            setcolor(YELLOW);
            rectangle(ex, ey, ex + ew, ey + eh);
            setcolor(WHITE);
            outtextxy(ex + 3, ey + 16, "ПРИКАЗ");
        }
        else if (list[i].type == 2) // Лужа кофе
        {
            setcolor(BROWN);
            setfillstyle(SOLID_FILL, BROWN);
            fillellipse(ex + ew / 2, ey + 5, ew / 2, 5);
        }
        else if (list[i].type == 3) // Бонус: Справка (щит)
        {
            setcolor(LIGHTCYAN);
            setfillstyle(SOLID_FILL, LIGHTCYAN);
            bar(ex, ey, ex + ew, ey + eh);
            setcolor(WHITE);
            rectangle(ex, ey, ex + ew, ey + eh);
            setcolor(BLACK);
            outtextxy(ex + 3, ey + 10, "СПР");
        }
        else if (list[i].type == 4) // Бонус: Энергетик
        {
            setcolor(YELLOW);
            setfillstyle(SOLID_FILL, YELLOW);
            bar(ex, ey, ex + ew, ey + eh);
            setcolor(WHITE);
            rectangle(ex, ey, ex + ew, ey + eh);
            setcolor(BLACK);
            outtextxy(ex + 3, ey + 10, "КОФ");
        }
    }
}

bool checkHit(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh)
{
    return ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by;
}

int main()
{
    initwindow(640, 480, "Maked by DenisLikeGPT - Побег от декана", 0, 0, true);

    const int GROUND_Y = 380;
    const int MAX_ENT = 16;
    Entity entities[MAX_ENT];
    for (int i = 0; i < MAX_ENT; i++)
        entities[i].active = 0;

    int gameState = 0; // 0 - меню, 1 - игра, 2 - пойман
    int difficulty = 1;
    int soundOn = 1;
    int tick = 0;

    float score = 0.0f;
    int bestScore = loadBest();
    float speed = 6.0f;
    float deanDist = 110.0f;

    int playerX = 165;
    float playerY = (float)GROUND_Y;
    float playerVy = 0.0f;
    int playerH = 56;
    int jumps = 0;
    int shieldTimer = 0;
    int coffeeTimer = 0;
    int flashTimer = 0;
    char flashText[32] = "";
    int nextSpawn = 45;

    bool upP = false, downP = false, jumpP = false, enterP = false, mP = false;

    const char *courseNames[4] = {
        "1 КУРС - ЛЁГКИЙ  (x1.0)",
        "2 КУРС - НОРМА   (x1.5)",
        "3 КУРС - СЛОЖНО  (x2.0)",
        "4 КУРС - ХАРДКОР (x3.0)"};
    float baseSpeeds[4] = {5.5f, 6.8f, 8.2f, 9.8f};
    float mults[4] = {1.0f, 1.5f, 2.0f, 3.0f};

    while (true)
    {
        while (kbhit())
            getch(1);

        if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            break;

        if (GetAsyncKeyState('M') & 0x8000)
        {
            if (!mP)
            {
                soundOn = !soundOn;
                playTone(750, 25, soundOn);
                mP = true;
            }
        }
        else
            mP = false;

        if (gameState == 0)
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

            if (GetAsyncKeyState('1') & 0x8000)
                difficulty = 0;
            if (GetAsyncKeyState('2') & 0x8000)
                difficulty = 1;
            if (GetAsyncKeyState('3') & 0x8000)
                difficulty = 2;
            if (GetAsyncKeyState('4') & 0x8000)
                difficulty = 3;

            if ((GetAsyncKeyState(VK_RETURN) & 0x8000) || (GetAsyncKeyState(VK_SPACE) & 0x8000))
            {
                if (!enterP)
                {
                    score = 0.0f;
                    speed = baseSpeeds[difficulty];
                    deanDist = 110.0f;
                    playerY = (float)GROUND_Y;
                    playerVy = 0.0f;
                    jumps = 0;
                    shieldTimer = 0;
                    coffeeTimer = 0;
                    flashTimer = 0;
                    nextSpawn = 40;
                    for (int i = 0; i < MAX_ENT; i++)
                        entities[i].active = 0;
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
            bool wantJump = (GetAsyncKeyState(VK_SPACE) & 0x8000) || (GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000);
            if (wantJump)
            {
                if (!jumpP && jumps < 2)
                {
                    playerVy = (jumps == 0) ? -13.5f : -11.5f;
                    jumps++;
                    playTone(jumps == 1 ? 550 : 780, 25, soundOn);
                    jumpP = true;
                }
            }
            else
                jumpP = false;

            bool ducking = ((GetAsyncKeyState(VK_DOWN) & 0x8000) || (GetAsyncKeyState('S') & 0x8000)) && (playerY >= GROUND_Y);
            playerH = ducking ? 30 : 56;

            float curSpeed = speed + (coffeeTimer > 0 ? 3.5f : 0.0f);
            score += 0.2f * mults[difficulty];
            speed = baseSpeeds[difficulty] + (score / 300.0f);
            if (speed > baseSpeeds[difficulty] + 6.0f)
                speed = baseSpeeds[difficulty] + 6.0f;
            if (shieldTimer > 0)
                shieldTimer--;
            if (flashTimer > 0)
                flashTimer--;
            if (coffeeTimer > 0)
            {
                coffeeTimer--;
                deanDist += 0.25f;
                if (deanDist > 135.0f)
                    deanDist = 135.0f;
            }
            else
            {
                deanDist -= 0.03f;
                if (deanDist < 55.0f)
                    deanDist = 55.0f;
            }
            playerY += playerVy;
            if (playerY < GROUND_Y)
            {
                playerVy += 0.75f;
            }
            else
            {
                playerY = (float)GROUND_Y;
                playerVy = 0.0f;
                jumps = 0;
            }
            nextSpawn--;
            if (nextSpawn <= 0)
            {
                for (int i = 0; i < MAX_ENT; i++)
                {
                    if (!entities[i].active)
                    {
                        entities[i].active = 1;
                        entities[i].x = 660.0f;
                        int r = rand() % 100;
                        if (r < 36)
                        {
                            entities[i].type = 0;
                            entities[i].y = GROUND_Y - 36;
                            entities[i].w = 38;
                            entities[i].h = 36;
                        }
                        else if (r < 68)
                        {
                            entities[i].type = 1;
                            entities[i].y = GROUND_Y - 82;
                            entities[i].w = 48;
                            entities[i].h = 44;
                        }
                        else if (r < 85)
                        {
                            entities[i].type = 2;
                            entities[i].y = GROUND_Y - 8;
                            entities[i].w = 50;
                            entities[i].h = 10;
                        }
                        else if (r < 93)
                        {
                            entities[i].type = 3;
                            entities[i].y = GROUND_Y - ((rand() % 2 == 0) ? 40 : 92);
                            entities[i].w = 28;
                            entities[i].h = 26;
                        }
                        else
                        {
                            entities[i].type = 4;
                            entities[i].y = GROUND_Y - ((rand() % 2 == 0) ? 40 : 92);
                            entities[i].w = 28;
                            entities[i].h = 26;
                        }
                        break;
                    }
                }
                nextSpawn = 45 + rand() % 35;
            }
            int px = playerX + 3;
            int py = (int)playerY - playerH + 2;
            int pw = 20;
            int ph = playerH - 2;
            for (int i = 0; i < MAX_ENT; i++)
            {
                if (!entities[i].active)
                    continue;
                entities[i].x -= curSpeed;
                if (checkHit(px, py, pw, ph, (int)entities[i].x, entities[i].y, entities[i].w, entities[i].h))
                {
                    if (entities[i].type == 3)
                    {
                        shieldTimer = 300;
                        snprintf(flashText, sizeof(flashText), "СПРАВКА (ЩИТ)!");
                        flashTimer = 25;
                        playTone(1050, 35, soundOn);
                    }
                    else if (entities[i].type == 4)
                    {
                        coffeeTimer = 180;
                        score += 25.0f;
                        snprintf(flashText, sizeof(flashText), "КОФЕ +25!");
                        flashTimer = 25;
                        playTone(1200, 35, soundOn);
                    }
                    else
                    {
                        if (shieldTimer > 0)
                        {
                            shieldTimer = 0;
                            snprintf(flashText, sizeof(flashText), "СПРАВКА СПАСЛА!");
                            flashTimer = 25;
                            playTone(900, 40, soundOn);
                        }
                        else
                        {
                            deanDist -= (entities[i].type == 2) ? 35.0f : 55.0f;
                            snprintf(flashText, sizeof(flashText), "ДЕКАН БЛИЗКО!");
                            flashTimer = 25;
                            playTone(220, 60, soundOn);
                            if (deanDist <= 0.0f)
                            {
                                deanDist = 0.0f;
                                gameState = 2;
                                if ((int)score > bestScore)
                                {
                                    bestScore = (int)score;
                                    saveBest(bestScore);
                                }
                                playTone(160, 180, soundOn);
                            }
                        }
                    }
                    entities[i].active = 0;
                }
                else if (entities[i].x + entities[i].w < -40)
                {
                    entities[i].active = 0;
                }
            }
        }
        else if (gameState == 2)
        {
            if ((GetAsyncKeyState(VK_RETURN) & 0x8000) || (GetAsyncKeyState(VK_SPACE) & 0x8000))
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
        drawCorridor(tick, speed, gameState);
        drawEntities(entities, MAX_ENT);
        drawDean(playerX - (int)deanDist, GROUND_Y, tick);
        drawStudent(playerX, (int)playerY, playerH, tick, shieldTimer, coffeeTimer);
        // Верхний HUD
        setcolor(BLUE);
        setfillstyle(SOLID_FILL, BLUE);
        bar(16, 16, 624, 42);
        setcolor(YELLOW);
        rectangle(16, 16, 624, 42);
        char hud[96];
        snprintf(hud, sizeof(hud), "ДИСТАНЦИЯ:%d м   РЕКОРД:%d м   [M]ЗВУК:%s", (int)score, bestScore, soundOn ? "ВКЛ" : "ВЫКЛ");
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(26, 25, hud);
        if (flashTimer > 0 && gameState == 1)
        {
            setcolor(YELLOW);
            outtextxy(playerX - 15, (int)playerY - playerH - 22, flashText);
        }
        // Рамка экрана
        setcolor(YELLOW);
        rectangle(8, 8, 632, 472);
        if (gameState == 0)
        {
            setcolor(BLUE);
            setfillstyle(SOLID_FILL, BLUE);
            bar(130, 110, 510, 360);
            setcolor(YELLOW);
            rectangle(130, 110, 510, 360);
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
            outtextxy(190, 128, "ПОБЕГ ОТ ДЕКАНА");
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
            for (int d = 0; d < 4; d++)
            {
                int by = 168 + d * 30;
                if (d == difficulty)
                {
                    setcolor(RED);
                    setfillstyle(SOLID_FILL, RED);
                    bar(160, by, 480, by + 22);
                    setcolor(YELLOW);
                    rectangle(160, by, 480, by + 22);
                    setcolor(WHITE);
                }
                else
                    setcolor(LIGHTGRAY);
                outtextxy(180, by + 7, courseNames[d]);
            }
            setcolor(LIGHTGREEN);
            outtextxy(175, 305, "[W/S] ПРЫЖОК/ПОДКАТ   [SPACE] ПРЫЖОК x2");
            setcolor(YELLOW);
            outtextxy(195, 330, "НАЖМИТЕ [ENTER] ДЛЯ СТАРТА");
        }
        else if (gameState == 2)
        {
            setcolor(RED);
            setfillstyle(SOLID_FILL, RED);
            bar(165, 165, 475, 315);
            setcolor(YELLOW);
            rectangle(165, 165, 475, 315);
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
            outtextxy(215, 185, "ДЕКАН ДОГНАЛ!");
            char res[64];
            snprintf(res, sizeof(res), "ДИСТАНЦИЯ: %d м   РЕКОРД: %d м", (int)score, bestScore);
            setcolor(WHITE);
            settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
            outtextxy(205, 232, res);
            setcolor(YELLOW);
            outtextxy(200, 270, "[ENTER] / [ПРОБЕЛ] - В МЕНЮ");
        }
        swapbuffers();
        tick++;
        delay(30);
    }
    closegraph();
    return 0;
}