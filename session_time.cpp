#include <windows.h>
#include <graphics.h>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <cmath>

int loadHighScore()
{
    int best = 0;
    FILE *f = fopen("record.txt", "r");
    if (f)
    {
        if (fscanf(f, "%d", &best) != 1)
            best = 0;
        fclose(f);
    }
    return best;
}

void saveHighScore(int best)
{
    FILE *f = fopen("record.txt", "w");
    if (f)
    {
        fprintf(f, "%d", best);
        fclose(f);
    }
}

void playTone(int freq, int dur, int soundOn)
{
    if (soundOn)
    {
        Beep(freq, dur);
    }
}

void pasteFromClipboard(char *buffer, int maxLen)
{
    if (!OpenClipboard(NULL))
        return;
    HANDLE hData = GetClipboardData(CF_TEXT);
    if (hData != NULL)
    {
        char *pszText = (char *)GlobalLock(hData);
        if (pszText != NULL)
        {
            int j = 0;
            for (int i = 0; pszText[i] != '\0' && j < maxLen - 1; i++)
            {
                unsigned char c = (unsigned char)pszText[i];
                if (c >= 32 && c != 127)
                {
                    buffer[j++] = (char)c;
                }
            }
            buffer[j] = '\0';
            GlobalUnlock(hData);
        }
    }
    CloseClipboard();
}

void drawSwordBanner(int x, int y, const char *title)
{
    setcolor(LIGHTGRAY);
    setfillstyle(SOLID_FILL, LIGHTGRAY);
    bar(x - 195, y - 5, x + 175, y + 5);
    int tip[] = {x + 175, y - 6, x + 205, y, x + 175, y + 6};
    fillpoly(3, tip);

    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    bar(x - 180, y - 14, x - 172, y + 14);
    bar(x - 205, y - 4, x - 180, y + 4);
    fillellipse(x - 207, y, 5, 5);

    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    bar(x - 155, y - 16, x + 165, y + 16);
    setcolor(YELLOW);
    rectangle(x - 155, y - 16, x + 165, y + 16);

    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(x - 142, y - 8, title);
}

void drawIceKingdom(int x, int y, int iceColor)
{
    setcolor(iceColor);
    setfillstyle(SOLID_FILL, iceColor);
    int p1[] = {x - 55, y, x - 35, y - 115, x - 10, y};
    fillpoly(3, p1);
    int p2[] = {x - 20, y, x + 5, y - 155, x + 32, y};
    fillpoly(3, p2);
    int p3[] = {x + 20, y, x + 48, y - 95, x + 70, y};
    fillpoly(3, p3);

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    int cap1[] = {x - 35, y - 115, x - 41, y - 82, x - 28, y - 82};
    fillpoly(3, cap1);
    int cap2[] = {x + 5, y - 155, x - 4, y - 112, x + 14, y - 112};
    fillpoly(3, cap2);
}

void drawDekanatWindow(int x, int y, int tick)
{
    int blink = (tick / 6) % 2 == 0;
    setcolor(BROWN);
    setfillstyle(SOLID_FILL, BROWN);
    bar(x - 36, y - 92, x + 36, y);

    setcolor(blink ? YELLOW : LIGHTCYAN);
    setfillstyle(SOLID_FILL, blink ? YELLOW : LIGHTCYAN);
    bar(x - 28, y - 74, x + 28, y - 34);

    setcolor(BLACK);
    rectangle(x - 28, y - 74, x + 28, y - 34);
    line(x - 28, y - 50, x + 28, y - 50);

    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    bar(x - 34, y - 90, x + 34, y - 76);
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(x - 31, y - 87, "ƒ≈ ¿Õ¿“");

    setcolor(blink ? GREEN : RED);
    outtextxy(x - 25, y - 46, "—ƒ¿“‹[S]");
}

void drawFinnStudent(int x, int y, int shirtColor, int tick)
{
    int wave = (tick / 8) % 2 == 0 ? 0 : -4;

    setcolor(GREEN);
    setfillstyle(SOLID_FILL, GREEN);
    fillellipse(x - 14, y - 46, 10, 16);

    setcolor(BLACK);
    setlinestyle(SOLID_LINE, 0, 3);
    line(x - 7, y - 26, x - 9, y - 4);
    line(x + 7, y - 26, x + 9, y - 4);
    setlinestyle(SOLID_LINE, 0, 1);

    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(x - 11, y - 2, 6, 3);
    fillellipse(x + 11, y - 2, 6, 3);

    setcolor(BLUE);
    setfillstyle(SOLID_FILL, BLUE);
    bar(x - 12, y - 34, x + 12, y - 22);

    setcolor(shirtColor);
    setfillstyle(SOLID_FILL, shirtColor);
    bar(x - 13, y - 56, x + 13, y - 34);

    setcolor(LIGHTRED);
    setlinestyle(SOLID_LINE, 0, 3);
    line(x - 13, y - 52, x - 22, y - 34);
    line(x + 13, y - 52, x + 24, y - 42 + wave);
    setlinestyle(SOLID_LINE, 0, 1);

    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    bar(x + 21, y - 56 + wave, x + 37, y - 36 + wave);
    setcolor(YELLOW);
    rectangle(x + 21, y - 56 + wave, x + 37, y - 36 + wave);
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(x + 26, y - 50 + wave, "2");

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(x - 14, y - 82, x + 14, y - 56);
    fillellipse(x, y - 82, 14, 10);
    fillellipse(x - 10, y - 92, 4, 8);
    fillellipse(x + 10, y - 92, 4, 8);

    setcolor(LIGHTRED);
    setfillstyle(SOLID_FILL, LIGHTRED);
    fillellipse(x, y - 70, 10, 8);

    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(x - 4, y - 71, 2, 2);
    fillellipse(x + 4, y - 71, 2, 2);
    circle(x, y - 66, 3);
}

void drawJakeCoffee(int x, int y, int dogColor, int tick)
{
    int steamOffset = (tick / 5) % 4;

    setcolor(dogColor);
    setlinestyle(SOLID_LINE, 0, 4);
    line(x - 10, y - 22, x - 12, y - 2);
    line(x + 10, y - 22, x + 12, y - 2);
    setlinestyle(SOLID_LINE, 0, 1);

    setcolor(dogColor);
    setfillstyle(SOLID_FILL, dogColor);
    bar(x - 16, y - 64, x + 16, y - 20);
    fillellipse(x, y - 64, 16, 14);
    fillellipse(x, y - 20, 16, 10);

    fillellipse(x - 17, y - 56, 4, 9);
    fillellipse(x + 17, y - 56, 4, 9);

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(x - 6, y - 62, 5, 5);
    fillellipse(x + 6, y - 62, 5, 5);
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(x - 5, y - 62, 3, 3);
    fillellipse(x + 7, y - 62, 3, 3);

    setcolor(dogColor);
    setfillstyle(SOLID_FILL, dogColor);
    fillellipse(x, y - 54, 7, 4);
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(x, y - 56, 3, 2);

    setcolor(dogColor);
    setlinestyle(SOLID_LINE, 0, 3);
    line(x - 16, y - 44, x - 26, y - 34);
    line(x + 16, y - 44, x + 26, y - 36);
    setlinestyle(SOLID_LINE, 0, 1);

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(x + 23, y - 44, x + 34, y - 31);
    setcolor(BROWN);
    bar(x + 24, y - 43, x + 33, y - 40);
    setcolor(WHITE);
    line(x + 26, y - 47 - steamOffset, x + 28, y - 55 - steamOffset);
    line(x + 31, y - 49 - steamOffset, x + 33, y - 57 - steamOffset);

    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    int hat[] = {x - 12, y - 74, x + 12, y - 74, x + 16, y - 90, x - 2, y - 88};
    fillpoly(4, hat);
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(x - 13, y - 77, x + 13, y - 72);
    fillellipse(x + 17, y - 90, 4, 4);
}

void drawBMO(int x, int y, int tick)
{
    setcolor(CYAN);
    setfillstyle(SOLID_FILL, CYAN);
    bar(x - 17, y - 46, x + 17, y - 10);

    int alert = (tick / 10) % 2 == 0;
    setcolor(alert ? RED : LIGHTGREEN);
    setfillstyle(SOLID_FILL, alert ? RED : LIGHTGREEN);
    bar(x - 13, y - 42, x + 13, y - 24);

    setcolor(alert ? YELLOW : RED);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    if (alert)
    {
        outtextxy(x - 11, y - 37, "222");
    }
    else
    {
        outtextxy(x - 4, y - 37, "2");
    }

    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    bar(x - 9, y - 19, x - 5, y - 15);
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    fillellipse(x + 7, y - 17, 2, 2);

    setcolor(BLACK);
    setlinestyle(SOLID_LINE, 0, 2);
    line(x - 7, y - 10, x - 7, y - 2);
    line(x + 7, y - 10, x + 7, y - 2);
    line(x - 17, y - 26, x - 24, y - 18);
    line(x + 17, y - 26, x + 24, y - 18);
    setlinestyle(SOLID_LINE, 0, 1);

    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    int hat[] = {x - 10, y - 46, x + 10, y - 46, x, y - 60};
    fillpoly(3, hat);
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(x, y - 61, 3, 3);
}

void drawProfessor(int x, int y, int profType, int tick, int attackTimer, int targetX)
{
    int pulse = (tick / 4) % 3;
    int robeCol = (profType == 0) ? BLUE : ((profType == 1) ? RED : DARKGRAY);
    int skinCol = (profType == 0) ? LIGHTBLUE : ((profType == 1) ? YELLOW : LIGHTGREEN);
    int boltCol = (profType == 0) ? LIGHTCYAN : ((profType == 1) ? YELLOW : LIGHTGREEN);

    setcolor(robeCol);
    setfillstyle(SOLID_FILL, robeCol);
    int robe[] = {x - 26, y, x + 26, y, x + 16, y - 66, x - 16, y - 66};
    fillpoly(4, robe);

    setcolor(skinCol);
    setfillstyle(SOLID_FILL, skinCol);
    fillellipse(x, y - 76, 13, 12);

    if (profType == 0)
    {
        setcolor(WHITE);
        setfillstyle(SOLID_FILL, WHITE);
        int beard[] = {x - 16, y - 72, x + 16, y - 72, x + 12, y - 22, x, y - 14, x - 12, y - 22};
        fillpoly(5, beard);

        setcolor(YELLOW);
        setfillstyle(SOLID_FILL, YELLOW);
        int crown[] = {
            x - 12, y - 85, x + 12, y - 85,
            x + 12, y - 98, x + 6, y - 91,
            x, y - 102, x - 6, y - 91,
            x - 12, y - 98};
        fillpoly(7, crown);
    }
    else if (profType == 1)
    {
        setcolor(LIGHTRED);
        setfillstyle(SOLID_FILL, LIGHTRED);
        int hair[] = {
            x - 14, y - 84, x + 14, y - 84,
            x + 10, y - 104, x + 4, y - 92,
            x, y - 108, x - 4, y - 92,
            x - 10, y - 104};
        fillpoly(7, hair);
        setcolor(YELLOW);
        bar(x - 16, y - 50, x + 16, y - 44);
    }
    else
    {
        setcolor(GREEN);
        setfillstyle(SOLID_FILL, GREEN);
        int hood[] = {x - 16, y - 66, x + 16, y - 66, x + 13, y - 90, x - 13, y - 90};
        fillpoly(4, hood);
        setcolor(BROWN);
        setfillstyle(SOLID_FILL, BROWN);
        int hornL[] = {x - 12, y - 86, x - 22, y - 104, x - 8, y - 90};
        fillpoly(3, hornL);
        int hornR[] = {x + 12, y - 86, x + 22, y - 104, x + 8, y - 90};
        fillpoly(3, hornR);
    }

    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(x - 5, y - 78, 3, 3);
    fillellipse(x + 5, y - 78, 3, 3);
    setcolor(profType == 2 ? RED : BLACK);
    fillellipse(x - 5, y - 78, 1, 1);
    fillellipse(x + 5, y - 78, 1, 1);
    setcolor(robeCol);
    setlinestyle(SOLID_LINE, 0, 4);
    line(x - 16, y - 56, x - 34, y - 68);
    line(x + 16, y - 56, x + 34, y - 68);
    setlinestyle(SOLID_LINE, 0, 1);
    setcolor(YELLOW);
    circle(x - 38, y - 72, 11 + pulse);
    circle(x + 38, y - 72, 11 + pulse);
    setcolor(boltCol);
    setfillstyle(SOLID_FILL, boltCol);
    fillellipse(x - 38, y - 72, 9, 9);
    fillellipse(x + 38, y - 72, 9, 9);
    setcolor(BLACK);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(x - 41, y - 76, "2");
    outtextxy(x + 35, y - 76, "2");
    const char *warnText = (profType == 0) ? "«¿ÃŒ–Œ∆”!" : ((profType == 1) ? "—œ¿Àﬁ!" : "œ–Œ ÀﬂÕ”!");
    const char *hitText = (profType == 0) ? "À®ƒ!" : ((profType == 1) ? "Œ√ŒÕ‹!" : "’¿Œ—!");
    if (attackTimer > 20)
    {
        setcolor(boltCol);
        circle(targetX, 425, 22 - (attackTimer - 20) / 2);
        line(targetX - 26, 425, targetX + 26, 425);
        line(targetX, 399, targetX, 451);
        outtextxy(targetX - 26, 385, warnText);
    }
    else if (attackTimer > 0)
    {
        setcolor(boltCol);
        setlinestyle(SOLID_LINE, 0, 3);
        line(x, y - 75, (x + targetX) / 2 + 12, 260);
        line((x + targetX) / 2 + 12, 260, targetX, 430);
        setlinestyle(SOLID_LINE, 0, 1);
        setcolor(YELLOW);
        setfillstyle(SOLID_FILL, YELLOW);
        fillellipse(targetX, 430, 18, 12);
        setcolor(RED);
        outtextxy(targetX - 18, 412, hitText);
    }
}
void drawPlayerWithCart(int x, int y, int dir, int tick, int flashTimer, const char *flashText, int isMoving, int cartLoad, int coffeeBoost, int dashTimer, int hasGodMode, int hasShield, int hasMagnet, int freezeTimer, int confuseTimer, const char *playerName)
{
    int step = (isMoving && ((tick / 3) % 2 == 0)) ? 4 : (isMoving ? -4 : 0);
    if (hasGodMode || hasShield)
    {
        setcolor(hasGodMode ? ((tick / 3) % 2 == 0 ? YELLOW : LIGHTMAGENTA) : LIGHTCYAN);
        circle(x, y - 42, 46);
    }
    if (hasMagnet)
    {
        setcolor(MAGENTA);
        circle(x + 38 * dir, y - 24, 34 + (tick % 8));
    }
    if (dashTimer > 0)
    {
        setcolor(LIGHTCYAN);
        line(x - 25 * dir, y - 45, x - 55 * dir, y - 45);
        line(x - 20 * dir, y - 25, x - 48 * dir, y - 25);
    }
    setcolor(BLACK);
    setlinestyle(SOLID_LINE, 0, 3);
    line(x - 5, y - 22, x - 5 - step, y - 2);
    line(x + 5, y - 22, x + 5 + step, y - 2);
    setlinestyle(SOLID_LINE, 0, 1);
    if (freezeTimer > 0)
    {
        setcolor(LIGHTCYAN);
        setfillstyle(SOLID_FILL, LIGHTCYAN);
        bar(x - 14, y - 24, x + 14, y);
    }
    setcolor(BLUE);
    setfillstyle(SOLID_FILL, BLUE);
    bar(x - 10, y - 34, x + 10, y - 21);
    int shirtCol = hasGodMode ? LIGHTMAGENTA : (coffeeBoost > 0 ? YELLOW : LIGHTGREEN);
    setcolor(shirtCol);
    setfillstyle(SOLID_FILL, shirtCol);
    bar(x - 11, y - 54, x + 11, y - 34);
    setcolor(LIGHTRED);
    setfillstyle(SOLID_FILL, LIGHTRED);
    fillellipse(x, y - 64, 9, 9);
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(x + 3 * dir, y - 66, 2, 2);
    line(x, y - 61, x + 5 * dir, y - 61);
    setcolor(RED);
    setfillstyle(SOLID_FILL, RED);
    int hat[] = {x - 10, y - 70, x + 10, y - 70, x - 4 * dir, y - 84};
    fillpoly(3, hat);
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(x - 11, y - 73, x + 11, y - 69);
    fillellipse(x - 5 * dir, y - 84, 3, 3);
    int nameLen = (int)strlen(playerName);
    if (nameLen < 1)
        nameLen = 1;
    int halfW = nameLen * 4 + 6;
    if (halfW < 20)
        halfW = 20;
    setcolor(hasGodMode ? MAGENTA : BLUE);
    setfillstyle(SOLID_FILL, hasGodMode ? MAGENTA : BLUE);
    bar(x - halfW, y - 103, x + halfW, y - 89);
    setcolor(YELLOW);
    rectangle(x - halfW, y - 103, x + halfW, y - 89);
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(x - nameLen * 4, y - 100, playerName);
    if (confuseTimer > 0)
    {
        setcolor(LIGHTGREEN);
        outtextxy(x - 6, y - 116, "?!");
    }
    int cx = x + 38 * dir;
    setcolor(LIGHTRED);
    setlinestyle(SOLID_LINE, 0, 3);
    line(x + 8 * dir, y - 46, cx - 22 * dir, y - 32);
    setlinestyle(SOLID_LINE, 0, 1);
    int layers = cartLoad;
    if (layers > 10)
        layers = 10;
    for (int k = 0; k < layers; k++)
    {
        int py = y - 36 - k * 5;
        int px = cx - 18 + (k % 3) * 4;
        setcolor(RED);
        setfillstyle(SOLID_FILL, RED);
        bar(px, py - 6, px + 26, py);
        setcolor(YELLOW);
        rectangle(px, py - 6, px + 26, py);
    }
    setcolor(DARKGRAY);
    setfillstyle(SOLID_FILL, DARKGRAY);
    int tub[] = {cx - 28, y - 32, cx + 28, y - 32, cx + 22, y - 10, cx - 22, y - 10};
    fillpoly(4, tub);
    setcolor(LIGHTGRAY);
    rectangle(cx - 28, y - 32, cx + 28, y - 32);
    if (cartLoad > 0)
    {
        char buf[16];
        snprintf(buf, sizeof(buf), "%d", cartLoad);
        setcolor(YELLOW);
        outtextxy(cx - 5, y - 26, buf);
    }
    setcolor(BLACK);
    setfillstyle(SOLID_FILL, BLACK);
    fillellipse(cx - 14, y - 6, 6, 6);
    fillellipse(cx + 14, y - 6, 6, 6);
    setcolor((coffeeBoost > 0 || hasGodMode) ? LIGHTRED : YELLOW);
    setfillstyle(SOLID_FILL, (coffeeBoost > 0 || hasGodMode) ? LIGHTRED : YELLOW);
    fillellipse(cx - 14, y - 6, 2, 2);
    fillellipse(cx + 14, y - 6, 2, 2);
    if (flashTimer > 0)
    {
        setcolor(YELLOW);
        outtextxy(cx - 28, y - 78 - layers * 4, flashText);
    }
}
void drawBadge(int x, int y, const char *label, int w, int bgCol)
{
    setcolor(bgCol);
    setfillstyle(SOLID_FILL, bgCol);
    bar(x, y, x + w, y + 14);
    setcolor(YELLOW);
    rectangle(x, y, x + w, y + 14);
    setcolor(WHITE);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    outtextxy(x + 4, y + 3, label);
}
void drawFlyingPaper(int x, int y)
{
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    int sheet[] = {x, y, x + 16, y - 4, x + 20, y + 12, x + 4, y + 16};
    fillpoly(4, sheet);
    setcolor(BLUE);
    line(x + 3, y + 3, x + 14, y);
    line(x + 4, y + 7, x + 15, y + 4);
    setcolor(RED);
    outtextxy(x + 7, y + 6, "2");
}
void drawCoffeeCupBonus(int x, int y)
{
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    bar(x, y, x + 16, y + 16);
    setcolor(BROWN);
    setfillstyle(SOLID_FILL, BROWN);
    bar(x + 2, y + 2, x + 14, y + 6);
    setcolor(YELLOW);
    rectangle(x, y, x + 16, y + 16);
}
void drawCoinBonus(int x, int y)
{
    setcolor(YELLOW);
    setfillstyle(SOLID_FILL, YELLOW);
    fillellipse(x + 8, y + 8, 8, 8);
    setcolor(RED);
    circle(x + 8, y + 8, 8);
    outtextxy(x + 5, y + 4, "P");
}
void drawStartMenu(int selectedDiff, int bestScore, const char *playerName, int tick)
{
    setcolor(BLUE);
    setfillstyle(SOLID_FILL, BLUE);
    bar(100, 108, 540, 398);
    setcolor(YELLOW);
    rectangle(100, 108, 540, 398);
    rectangle(104, 112, 536, 394);
    setcolor(YELLOW);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(175, 122, "¬€¡≈–»“≈  ”–—");
    const char *names[4] = {
        "1  ”–— - Œ◊≈Õ‹ À®√ »… (9 ÔÓÔ˚ÚÓÍ)",
        "2  ”–— - À®√ »…       (7 ÔÓÔ˚ÚÓÍ)",
        "3  ”–— - —–≈ƒÕ»…      (5 ÔÓÔ˚ÚÓÍ)",
        "4  ”–— - ’¿–ƒ Œ–      (3 ÔÓÔ˚ÚÍË, x2)"};
    int boxCols[4] = {LIGHTGREEN, GREEN, CYAN, RED};
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    for (int d = 0; d < 4; d++)
    {
        int by = 156 + d * 36;
        if (d == selectedDiff)
        {
            setcolor(boxCols[d]);
            setfillstyle(SOLID_FILL, boxCols[d]);
            bar(125, by, 515, by + 26);
            setcolor(YELLOW);
            rectangle(125, by, 515, by + 26);
            setcolor(d == 0 ? BLACK : WHITE);
            outtextxy(133, by + 9, (tick / 6) % 2 == 0 ? ">" : "-");
        }
        else
        {
            setcolor(DARKGRAY);
            setfillstyle(SOLID_FILL, DARKGRAY);
            bar(130, by + 2, 510, by + 24);
            setcolor(LIGHTGRAY);
        }
        outtextxy(148, by + 9, names[d]);
    }
    char info[64];
    snprintf(info, sizeof(info), "—“”ƒ≈Õ“: %s   –≈ Œ–ƒ: %d", playerName, bestScore);
    setcolor(LIGHTCYAN);
    outtextxy(195, 310, info);
    setcolor(YELLOW);
    outtextxy(142, 334, "[1 - 4] »À» [—“–≈À »] + [ENTER] - —“¿–“");
    setcolor(WHITE);
    outtextxy(180, 358, "[0] - Õ¿—“–Œ… » » ¬€¡Œ– »Ã≈Õ»");
}
void drawSettingsMenu(int cursor, int soundOn, int variant, int speedLevel, int profType, const char *playerName, int nameInputMode, const char *nameBuffer, int cheatMode, int cheatInputMode, const char *cheatBuffer, int cheatError, int resetDone, int tick)
{
    setcolor(DARKGRAY);
    setfillstyle(SOLID_FILL, DARKGRAY);
    bar(95, 92, 545, 434);
    setcolor(YELLOW);
    rectangle(95, 92, 545, 434);
    rectangle(99, 96, 541, 430);
    setcolor(YELLOW);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    outtextxy(235, 106, "Õ¿—“–Œ… »");
    const char *speedNames[3] = {"ÕŒ–Ã¿À‹Õ¿ﬂ", "¡€—“–¿ﬂ", "“”–¡Œ"};
    const char *profNames[3] = {"À≈ƒﬂÕŒ…  Œ–ŒÀ‹", "Œ√Õ≈ÕÕ€… ƒ≈ ¿Õ", "À»◊ (–≈ “Œ–)"};
    char rows[7][64];
    snprintf(rows[0], sizeof(rows[0]), "»Ãﬂ œ≈–—ŒÕ¿∆¿:     < %s > [ENTER]", playerName);
    snprintf(rows[1], sizeof(rows[1]), "«¬”  (8-¡»“):      < %s >", soundOn ? "¬ À" : "¬€ À");
    snprintf(rows[2], sizeof(rows[2]), "“≈Ã¿ ‘ŒÕ¿:         < %d / 20 >", variant + 1);
    snprintf(rows[3], sizeof(rows[3]), "— Œ–Œ—“‹:          < %s >", speedNames[speedLevel]);
    snprintf(rows[4], sizeof(rows[4]), "œ–≈œŒƒ¿¬¿“≈À‹:     < %s >", profNames[profType]);
    snprintf(rows[5], sizeof(rows[5]), "◊»“-ÃŒƒ:           [ %s ]", cheatMode ? "¿ “»¬≈Õ!" : "¬¬≈—“»  Œƒ");
    snprintf(rows[6], sizeof(rows[6]), "%s", resetDone ? "–≈ Œ–ƒ —¡–Œÿ≈Õ!" : "—¡–Œ—»“‹ –≈ Œ–ƒ    [ENTER]");
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
    for (int r = 0; r < 7; r++)
    {
        int ry = 138 + r * 30;
        if (r == cursor)
        {
            int selCol = (r == 6) ? RED : ((r == 5 && cheatMode) ? MAGENTA : BLUE);
            setcolor(selCol);
            setfillstyle(SOLID_FILL, selCol);
            bar(116, ry, 524, ry + 23);
            setcolor(YELLOW);
            rectangle(116, ry, 524, ry + 23);
            setcolor(WHITE);
            outtextxy(124, ry + 7, (tick / 6) % 2 == 0 ? ">" : "-");
        }
        else
        {
            setcolor(BLACK);
            setfillstyle(SOLID_FILL, BLACK);
            bar(120, ry + 2, 520, ry + 21);
            setcolor(LIGHTGRAY);
        }
        outtextxy(140, ry + 7, rows[r]);
    }
    if (nameInputMode)
    {
        setcolor(BLACK);
        setfillstyle(SOLID_FILL, BLACK);
        bar(116, 354, 524, 398);
        setcolor(LIGHTGREEN);
        rectangle(116, 354, 524, 398);
        outtextxy(124, 360, "¬¬≈ƒ»“≈ ÕŒ¬Œ≈ »Ãﬂ » Õ¿∆Ã»“≈ [ENTER]:");
        char disp[48];
        snprintf(disp, sizeof(disp), "%s_", nameBuffer);
        setcolor(YELLOW);
        outtextxy(124, 379, disp);
    }
    else if (cheatInputMode)
    {
        setcolor(BLACK);
        setfillstyle(SOLID_FILL, BLACK);
        bar(116, 354, 524, 398);
        setcolor(YELLOW);
        rectangle(116, 354, 524, 398);
        outtextxy(124, 360, "¬¬≈ƒ»“≈  Œƒ »À» [CTRL+V], «¿“≈Ã [ENTER]:");
        int len = (int)strlen(cheatBuffer);
        const char *showPtr = (len > 44) ? (cheatBuffer + len - 44) : cheatBuffer;
        char disp[64];
        snprintf(disp, sizeof(disp), "%s_", showPtr);
        setcolor(cheatError ? LIGHTRED : LIGHTGREEN);
        outtextxy(124, 379, disp);
    }
    else
    {
        setcolor(LIGHTCYAN);
        outtextxy(128, 360, "[W/S] ¬€¡Œ–   [A/D] »«Ã≈Õ»“‹   [0] «¿ –€“‹");
        setcolor(YELLOW);
        outtextxy(245, 384, "»√–¿ Õ¿ œ¿”«≈");
    }
}
void drawScene(int itemX[], int itemY[], int itemType[], int count, int variant, int tick, int denisX, int denisDir, int flashTimer, const char *flashText, int isMoving, int score, int bestScore, int lives, int cartLoad, int coffeeBoost, int dashTimer, int attackTimer, int targetX, int soundOn, int gameState, int difficulty, int settingsOpen, int settingsCursor, int speedLevel, int profType, const char *playerName, int nameInputMode, const char *nameBuffer, int cheatMode, int cheatInputMode, const char *cheatBuffer, int cheatError, int resetDone, int magnetBuff, int shieldBuff, int x5Buff, int freezeTimer, int fireRainTimer, int confuseTimer)
{
    int skyColors[5] = {BLUE, DARKGRAY, CYAN, MAGENTA, LIGHTBLUE};
    int frameColors[4] = {RED, YELLOW, GREEN, WHITE};
    int finnColors[3] = {LIGHTBLUE, CYAN, BLUE};
    int jakeColors[3] = {YELLOW, LIGHTRED, BROWN};
    int sky = (fireRainTimer > 0) ? RED : skyColors[variant % 5];
    int frame = frameColors[variant % 4];
    int finnCol = finnColors[variant % 3];
    int jakeCol = jakeColors[variant % 3];
    setbkcolor(sky);
    cleardevice();
    int iceCol = (sky == BLUE || sky == DARKGRAY || sky == RED) ? LIGHTCYAN : LIGHTBLUE;
    if (variant % 2 == 0)
    {
        drawIceKingdom(125, 420, iceCol);
    }
    else
    {
        drawIceKingdom(515, 420, iceCol);
    }
    setcolor(WHITE);
    setfillstyle(SOLID_FILL, WHITE);
    fillellipse(130, 125, 42, 15);
    fillellipse(165, 120, 32, 12);
    fillellipse(505, 118, 46, 16);
    fillellipse(470, 124, 30, 11);
    int hillCol = (variant % 3 == 1) ? LIGHTGREEN : WHITE;
    setcolor(hillCol);
    setfillstyle(SOLID_FILL, hillCol);
    fillellipse(170, 462, 260, 62);
    fillellipse(470, 462, 260, 62);
    int layout = variant % 4;
    if (layout == 0)
    {
        drawBMO(85, 415, tick);
        drawFinnStudent(195, 415, finnCol, tick);
        drawJakeCoffee(290, 415, jakeCol, tick);
        drawProfessor(460, 415, profType, tick, attackTimer, targetX);
    }
    else if (layout == 1)
    {
        drawProfessor(110, 415, profType, tick, attackTimer, targetX);
        drawJakeCoffee(285, 415, jakeCol, tick);
        drawFinnStudent(385, 415, finnCol, tick);
        drawBMO(485, 415, tick);
    }
    else if (layout == 2)
    {
        drawFinnStudent(110, 415, finnCol, tick);
        drawBMO(200, 415, tick);
        drawProfessor(345, 415, profType, tick, attackTimer, targetX);
        drawJakeCoffee(475, 415, jakeCol, tick);
    }
    else
    {
        drawJakeCoffee(105, 415, jakeCol, tick);
        drawFinnStudent(205, 415, finnCol, tick);
        drawProfessor(375, 415, profType, tick, attackTimer, targetX);
        drawBMO(485, 415, tick);
    }
    if (gameState != 0 && cartLoad >= 8)
    {
        drawDekanatWindow(582, 422, tick);
    }
    for (int i = 0; i < count; i++)
    {
        if (gameState == 0 && itemType[i] != 0)
            continue;
        if (itemType[i] == 1)
        {
            drawBadge(itemX[i], itemY[i], "2", 16, RED);
        }
        else if (itemType[i] == 2)
        {
            drawBadge(itemX[i], itemY[i], "Õ≈”ƒ", 40, RED);
        }
        else if (itemType[i] == 3)
        {
            drawBadge(itemX[i], itemY[i], "ƒŒÀ√", 40, RED);
        }
        else if (itemType[i] == 4)
        {
            drawFlyingPaper(itemX[i], itemY[i]);
        }
        else if (itemType[i] == 5)
        {
            drawBadge(itemX[i], itemY[i], "«¿◊®“", 48, GREEN);
        }
        else if (itemType[i] == 6)
        {
            drawCoffeeCupBonus(itemX[i], itemY[i]);
        }
        else if (itemType[i] == 7)
        {
            drawCoinBonus(itemX[i], itemY[i]);
        }
        else if (itemType[i] == 8)
        {
            drawBadge(itemX[i], itemY[i], "Ã¿√Õ»“", 56, MAGENTA);
        }
        else if (itemType[i] == 9)
        {
            drawBadge(itemX[i], itemY[i], "Ÿ»“", 32, CYAN);
        }
        else if (itemType[i] == 10)
        {
            drawBadge(itemX[i], itemY[i], "x5", 24, BROWN);
        }
        else
        {
            setcolor(WHITE);
            setfillstyle(SOLID_FILL, WHITE);
            fillellipse(itemX[i], itemY[i], 3, 3);
        }
    }
    int hasMagnet = (cheatMode || magnetBuff > 0);
    int hasShield = (cheatMode || shieldBuff > 0);
    drawPlayerWithCart(denisX, 456, denisDir, tick, flashTimer, flashText, isMoving, cartLoad, coffeeBoost, dashTimer, cheatMode, hasShield, hasMagnet, freezeTimer, confuseTimer, playerName);
    setcolor(frame);
    rectangle(10, 10, 630, 470);
    setcolor(YELLOW);
    rectangle(14, 14, 626, 466);
    if (variant % 2 == 0)
    {
        drawSwordBanner(320, 44, "¬–≈Ãﬂ Œ“◊»—À≈Õ»…!");
    }
    else
    {
        drawSwordBanner(320, 44, "SESSION TIME!");
    }
    if (gameState == 0)
    {
        if (!settingsOpen)
        {
            drawStartMenu(difficulty, bestScore, playerName, tick);
        }
    }
    else
    {
        const char *courseTags[4] = {"1  ”–—", "2  ”–—", "3  ”–—", "4  ”–—"};
        char hud[80];
        snprintf(hud, sizeof(hud), "—◊®“:%d  –≈ Œ–ƒ:%d  œŒœ€“ »:%d  [%s]", score, bestScore, lives, courseTags[difficulty]);
        setcolor(BLUE);
        setfillstyle(SOLID_FILL, BLUE);
        bar(22, 68, 435, 86);
        setcolor(YELLOW);
        rectangle(22, 68, 435, 86);
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(28, 73, hud);
        char ctrl[64];
        snprintf(ctrl, sizeof(ctrl), "[A/D] ¡≈√  [SHIFT] –€¬Œ   [0] Õ¿—“–Œ… »");
        setcolor(DARKGRAY);
        setfillstyle(SOLID_FILL, DARKGRAY);
        bar(22, 88, 355, 104);
        setcolor(LIGHTCYAN);
        outtextxy(28, 92, ctrl);
        int by = 73;
        if (cheatMode)
        {
            setcolor(LIGHTMAGENTA);
            outtextxy(445, by, "◊»“-ÃŒƒ: ON!");
            by += 14;
        }
        if (coffeeBoost > 0)
        {
            char bTxt[24];
            snprintf(bTxt, sizeof(bTxt), " Œ‘≈: %dÒ", (coffeeBoost + 29) / 30);
            setcolor(YELLOW);
            outtextxy(445, by, bTxt);
            by += 14;
        }
        if (magnetBuff > 0)
        {
            char bTxt[24];
            snprintf(bTxt, sizeof(bTxt), "Ã¿√Õ»“: %dÒ", (magnetBuff + 29) / 30);
            setcolor(LIGHTMAGENTA);
            outtextxy(445, by, bTxt);
            by += 14;
        }
        if (shieldBuff > 0)
        {
            char bTxt[24];
            snprintf(bTxt, sizeof(bTxt), "Ÿ»“: %dÒ", (shieldBuff + 29) / 30);
            setcolor(LIGHTCYAN);
            outtextxy(445, by, bTxt);
            by += 14;
        }
        if (x5Buff > 0)
        {
            char bTxt[24];
            snprintf(bTxt, sizeof(bTxt), "x5 Œ◊ »: %dÒ", (x5Buff + 29) / 30);
            setcolor(YELLOW);
            outtextxy(445, by, bTxt);
        }
    }
    if (gameState == 2 && !settingsOpen)
    {
        setcolor(RED);
        setfillstyle(SOLID_FILL, RED);
        bar(145, 170, 495, 325);
        setcolor(YELLOW);
        rectangle(145, 170, 495, 325);
        rectangle(149, 174, 491, 321);
        setcolor(YELLOW);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
        outtextxy(235, 190, "Œ“◊»—À≈Õ!");
        char res[64];
        snprintf(res, sizeof(res), "%s: %d   –≈ Œ–ƒ: %d", playerName, score, bestScore);
        setcolor(WHITE);
        settextstyle(DEFAULT_FONT, HORIZ_DIR, 1);
        outtextxy(205, 232, res);
        outtextxy(195, 262, "[ENTER] - »√–¿“‹ —ÕŒ¬¿");
        outtextxy(182, 286, "[BACKSPACE] - ¬€¡Œ–  ”–—¿");
    }
    if (settingsOpen)
    {
        drawSettingsMenu(settingsCursor, soundOn, variant, speedLevel, profType, playerName, nameInputMode, nameBuffer, cheatMode, cheatInputMode, cheatBuffer, cheatError, resetDone, tick);
    }
}
int spawnTypeByDiff(int i, int difficulty)
{
    if (i == 17)
        return 8;
    if (i == 33)
        return 9;
    if (i == 49)
        return 10;
    if (difficulty == 0)
    {
        if (i % 12 == 0)
            return 5;
        if (i % 15 == 0)
            return 6;
        if (i % 18 == 0)
            return 7;
        if (i % 11 == 0)
            return 1;
        if (i % 16 == 0)
            return 2;
        if (i % 19 == 0)
            return 3;
        if (i % 8 == 0)
            return 4;
        return 0;
    }
    else if (difficulty == 1)
    {
        if (i % 15 == 0)
            return 5;
        if (i % 19 == 0)
            return 6;
        if (i % 23 == 0)
            return 7;
        if (i % 9 == 0)
            return 1;
        if (i % 13 == 0)
            return 2;
        if (i % 15 == 0)
            return 3;
        if (i % 7 == 0)
            return 4;
        return 0;
    }
    else if (difficulty == 2)
    {
        if (i % 19 == 0)
            return 5;
        if (i % 23 == 0)
            return 6;
        if (i % 29 == 0)
            return 7;
        if (i % 7 == 0)
            return 1;
        if (i % 11 == 0)
            return 2;
        if (i % 13 == 0)
            return 3;
        if (i % 6 == 0)
            return 4;
        return 0;
    }
    else
    {
        if (i % 27 == 0)
            return 5;
        if (i % 31 == 0)
            return 6;
        if (i % 37 == 0)
            return 7;
        if (i % 5 == 0)
            return 1;
        if (i % 8 == 0)
            return 2;
        if (i % 9 == 0)
            return 3;
        if (i % 6 == 0)
            return 4;
        return 0;
    }
}
void resetRound(int itemX[], int itemY[], int itemType[], int count, int difficulty, int &score, int &lives, int &maxLives, int &cartLoad, int &coffeeBoost, int &dashTimer, int &attackTimer, int &denisX, int &denisDir, int &magnetBuff, int &shieldBuff, int &x5Buff, int &freezeTimer, int &fireRainTimer, int &confuseTimer)
{
    if (difficulty == 0)
        maxLives = 9;
    else if (difficulty == 1)
        maxLives = 7;
    else if (difficulty == 2)
        maxLives = 5;
    else
        maxLives = 3;
    lives = maxLives;
    score = 0;
    cartLoad = 0;
    coffeeBoost = 0;
    dashTimer = 0;
    attackTimer = 0;
    magnetBuff = 0;
    shieldBuff = 0;
    x5Buff = 0;
    freezeTimer = 0;
    fireRainTimer = 0;
    confuseTimer = 0;
    denisX = 300;
    denisDir = 1;
    for (int i = 0; i < count; i++)
    {
        itemX[i] = rand() % 520 + 30;
        itemY[i] = -(rand() % 420) + 20;
        itemType[i] = spawnTypeByDiff(i, difficulty);
    }
}
int main()
{
    initwindow(640, 480, "Maked by DenisLikeGPT", 0, 0, true);
    const int COUNT = 54;
    int itemX[COUNT], itemY[COUNT], itemType[COUNT];
    const char *SECRET_CODE = "9840794904914479004180335558591416572884492567628674161800709001";
    const char *PRESET_NAMES[9] = {
        "ƒ≈Õ»—", "—“”ƒ≈Õ“", "Ã¿ —", "¿Õƒ–≈…", "¿–“≈Ã", "ƒ»Ã¿", "—¿ÿ¿", "»¬¿Õ", "À≈’¿"};
    int presetIdx = 0;
    char playerName[24] = "ƒ≈Õ»—";
    int nameInputMode = 0;
    char nameBuffer[24] = "";
    int variant = 0;
    int tick = 0;
    int denisX = 300;
    int denisDir = 1;
    int flashTimer = 0;
    char flashText[32] = "+1 ƒŒÀ√!";
    int score = 0;
    int bestScore = loadHighScore();
    int maxLives = 5;
    int lives = 5;
    int cartLoad = 0;
    int coffeeBoost = 0;
    int dashTimer = 0;
    int dashCooldown = 0;
    int attackTimer = 0;
    int targetX = 300;
    int soundOn = 1;
    int gameState = 0;
    int difficulty = 2;
    int magnetBuff = 0;
    int shieldBuff = 0;
    int x5Buff = 0;
    int freezeTimer = 0;
    int fireRainTimer = 0;
    int confuseTimer = 0;
    int settingsOpen = 0;
    int settingsCursor = 0;
    int speedLevel = 0;
    int profType = 0;
    int cheatMode = 0;
    int cheatInputMode = 0;
    char cheatBuffer[110] = "";
    int cheatError = 0;
    int resetDone = 0;
    bool zeroPressed = false;
    bool escPressed = false;
    bool upPressed = false;
    bool downPressed = false;
    bool leftPressed = false;
    bool rightPressed = false;
    bool enterPressed = false;
    bool pastePressed = false;
    for (int i = 0; i < COUNT; i++)
    {
        itemX[i] = rand() % 520 + 30;
        itemY[i] = rand() % 430 + 20;
        itemType[i] = 0;
    }
    while (true)
    {
        if (nameInputMode)
        {
            while (kbhit())
            {
                int ch = getch(1);
                unsigned char uch = (unsigned char)ch;
                if (ch == 27)
                {
                    nameInputMode = 0;
                    while (kbhit())
                        getch(1);
                    break;
                }
                else if (ch == 13)
                {
                    if (strlen(nameBuffer) > 0)
                    {
                        snprintf(playerName, sizeof(playerName), "%s", nameBuffer);
                    }
                    nameInputMode = 0;
                    playTone(1000, 40, soundOn);
                    break;
                }
                else if (ch == 8)
                {
                    int len = (int)strlen(nameBuffer);
                    if (len > 0)
                        nameBuffer[len - 1] = '\0';
                }
                else if (uch >= 32 && uch != 127)
                {
                    int len = (int)strlen(nameBuffer);
                    if (len < 12)
                    {
                        nameBuffer[len] = (char)uch;
                        nameBuffer[len + 1] = '\0';
                    }
                }
            }
        }
        else if (cheatInputMode)
        {
            if ((GetAsyncKeyState(VK_CONTROL) & 0x8000) && (GetAsyncKeyState('V') & 0x8000))
            {
                if (!pastePressed)
                {
                    pasteFromClipboard(cheatBuffer, sizeof(cheatBuffer));
                    cheatError = 0;
                    while (kbhit())
                        getch(1);
                    playTone(850, 20, soundOn);
                    pastePressed = true;
                }
            }
            else
            {
                pastePressed = false;
            }
            while (kbhit())
            {
                int ch = getch(1);
                if (ch == 27)
                {
                    cheatInputMode = 0;
                    cheatError = 0;
                    while (kbhit())
                        getch(1);
                    break;
                }
                else if (ch == 13)
                {
                    if (strcmp(cheatBuffer, SECRET_CODE) == 0)
                    {
                        cheatMode = 1;
                        cheatInputMode = 0;
                        cheatError = 0;
                        playTone(1200, 60, soundOn);
                    }
                    else
                    {
                        cheatError = 1;
                        cheatBuffer[0] = '\0';
                        playTone(250, 80, soundOn);
                    }
                    break;
                }
                else if (ch == 8)
                {
                    int len = (int)strlen(cheatBuffer);
                    if (len > 0)
                        cheatBuffer[len - 1] = '\0';
                    cheatError = 0;
                }
                else if (ch == 22)
                {
                    pasteFromClipboard(cheatBuffer, sizeof(cheatBuffer));
                    cheatError = 0;
                }
                else if (ch >= 32 && ch <= 126)
                {
                    int len = (int)strlen(cheatBuffer);
                    if (len < 100)
                    {
                        cheatBuffer[len] = (char)ch;
                        cheatBuffer[len + 1] = '\0';
                    }
                    cheatError = 0;
                }
            }
        }
        else
        {
            while (kbhit())
                getch(1);
            if ((GetAsyncKeyState('0') & 0x8000) || (GetAsyncKeyState(VK_NUMPAD0) & 0x8000))
            {
                if (!zeroPressed)
                {
                    settingsOpen = !settingsOpen;
                    resetDone = 0;
                    playTone(800, 25, soundOn);
                    zeroPressed = true;
                }
            }
            else
            {
                zeroPressed = false;
            }
            if (GetAsyncKeyState(VK_ESCAPE) & 0x8000)
            {
                if (!escPressed)
                {
                    if (settingsOpen)
                    {
                        settingsOpen = 0;
                        resetDone = 0;
                        playTone(600, 25, soundOn);
                    }
                    else
                    {
                        break;
                    }
                    escPressed = true;
                }
            }
            else
            {
                escPressed = false;
            }
        }
        int isMoving = 0;
        if (settingsOpen && !cheatInputMode && !nameInputMode)
        {
            if ((GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000))
            {
                if (!upPressed)
                {
                    settingsCursor = (settingsCursor + 6) % 7;
                    playTone(650, 20, soundOn);
                    upPressed = true;
                }
            }
            else
            {
                upPressed = false;
            }
            if ((GetAsyncKeyState(VK_DOWN) & 0x8000) || (GetAsyncKeyState('S') & 0x8000))
            {
                if (!downPressed)
                {
                    settingsCursor = (settingsCursor + 1) % 7;
                    playTone(650, 20, soundOn);
                    downPressed = true;
                }
            }
            else
            {
                downPressed = false;
            }
            int changeDir = 0;
            bool isEnterAction = false;
            if ((GetAsyncKeyState(VK_RIGHT) & 0x8000) || (GetAsyncKeyState('D') & 0x8000))
            {
                if (!rightPressed)
                {
                    changeDir = 1;
                    rightPressed = true;
                }
            }
            else
            {
                rightPressed = false;
            }
            if ((GetAsyncKeyState(VK_LEFT) & 0x8000) || (GetAsyncKeyState('A') & 0x8000))
            {
                if (!leftPressed)
                {
                    changeDir = -1;
                    leftPressed = true;
                }
            }
            else
            {
                leftPressed = false;
            }
            if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
                if (!enterPressed)
                {
                    changeDir = 1;
                    isEnterAction = true;
                    enterPressed = true;
                }
            }
            else
            {
                enterPressed = false;
            }
            if (changeDir != 0)
            {
                if (settingsCursor == 0)
                {
                    if (isEnterAction)
                    {
                        nameInputMode = 1;
                        nameBuffer[0] = '\0';
                        while (kbhit())
                            getch(1);
                        playTone(900, 25, soundOn);
                    }
                    else
                    {
                        presetIdx = (presetIdx + 9 + changeDir) % 9;
                        snprintf(playerName, sizeof(playerName), "%s", PRESET_NAMES[presetIdx]);
                        playTone(750, 20, soundOn);
                    }
                }
                else if (settingsCursor == 1)
                {
                    soundOn = !soundOn;
                    playTone(850, 25, soundOn);
                }
                else if (settingsCursor == 2)
                {
                    variant = (variant + 20 + changeDir) % 20;
                    playTone(750, 20, soundOn);
                }
                else if (settingsCursor == 3)
                {
                    speedLevel = (speedLevel + 3 + changeDir) % 3;
                    playTone(750, 20, soundOn);
                }
                else if (settingsCursor == 4)
                {
                    profType = (profType + 3 + changeDir) % 3;
                    playTone(750, 20, soundOn);
                }
                else if (settingsCursor == 5)
                {
                    if (cheatMode)
                    {
                        cheatMode = 0;
                        playTone(500, 30, soundOn);
                    }
                    else
                    {
                        cheatInputMode = 1;
                        cheatBuffer[0] = '\0';
                        cheatError = 0;
                        while (kbhit())
                            getch(1);
                        playTone(900, 25, soundOn);
                    }
                }
                else if (settingsCursor == 6)
                {
                    bestScore = 0;
                    saveHighScore(0);
                    resetDone = 1;
                    playTone(500, 45, soundOn);
                }
            }
        }
        else if (!settingsOpen && gameState == 0)
        {
            if ((GetAsyncKeyState(VK_UP) & 0x8000) || (GetAsyncKeyState('W') & 0x8000))
            {
                if (!upPressed)
                {
                    difficulty = (difficulty + 3) % 4;
                    playTone(650, 20, soundOn);
                    upPressed = true;
                }
            }
            else
            {
                upPressed = false;
            }
            if ((GetAsyncKeyState(VK_DOWN) & 0x8000) || (GetAsyncKeyState('S') & 0x8000))
            {
                if (!downPressed)
                {
                    difficulty = (difficulty + 1) % 4;
                    playTone(650, 20, soundOn);
                    downPressed = true;
                }
            }
            else
            {
                downPressed = false;
            }
            if ((GetAsyncKeyState('1') & 0x8000) || (GetAsyncKeyState(VK_NUMPAD1) & 0x8000))
            {
                difficulty = 0;
                resetRound(itemX, itemY, itemType, COUNT, difficulty, score, lives, maxLives, cartLoad, coffeeBoost, dashTimer, attackTimer, denisX, denisDir, magnetBuff, shieldBuff, x5Buff, freezeTimer, fireRainTimer, confuseTimer);
                gameState = 1;
                playTone(950, 45, soundOn);
            }
            else if ((GetAsyncKeyState('2') & 0x8000) || (GetAsyncKeyState(VK_NUMPAD2) & 0x8000))
            {
                difficulty = 1;
                resetRound(itemX, itemY, itemType, COUNT, difficulty, score, lives, maxLives, cartLoad, coffeeBoost, dashTimer, attackTimer, denisX, denisDir, magnetBuff, shieldBuff, x5Buff, freezeTimer, fireRainTimer, confuseTimer);
                gameState = 1;
                playTone(950, 45, soundOn);
            }
            else if ((GetAsyncKeyState('3') & 0x8000) || (GetAsyncKeyState(VK_NUMPAD3) & 0x8000))
            {
                difficulty = 2;
                resetRound(itemX, itemY, itemType, COUNT, difficulty, score, lives, maxLives, cartLoad, coffeeBoost, dashTimer, attackTimer, denisX, denisDir, magnetBuff, shieldBuff, x5Buff, freezeTimer, fireRainTimer, confuseTimer);
                gameState = 1;
                playTone(950, 45, soundOn);
            }
            else if ((GetAsyncKeyState('4') & 0x8000) || (GetAsyncKeyState(VK_NUMPAD4) & 0x8000))
            {
                difficulty = 3;
                resetRound(itemX, itemY, itemType, COUNT, difficulty, score, lives, maxLives, cartLoad, coffeeBoost, dashTimer, attackTimer, denisX, denisDir, magnetBuff, shieldBuff, x5Buff, freezeTimer, fireRainTimer, confuseTimer);
                gameState = 1;
                playTone(950, 45, soundOn);
            }
            if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
                if (!enterPressed)
                {
                    resetRound(itemX, itemY, itemType, COUNT, difficulty, score, lives, maxLives, cartLoad, coffeeBoost, dashTimer, attackTimer, denisX, denisDir, magnetBuff, shieldBuff, x5Buff, freezeTimer, fireRainTimer, confuseTimer);
                    gameState = 1;
                    playTone(950, 45, soundOn);
                    enterPressed = true;
                }
            }
            else
            {
                enterPressed = false;
            }
        }
        else if (!settingsOpen && gameState == 1)
        {
            int baseDenisSpeed = 8 + speedLevel * 3;
            int moveSpeed = (coffeeBoost > 0 || cheatMode) ? (baseDenisSpeed + 6) : baseDenisSpeed;
            if (freezeTimer > 0)
                moveSpeed = 3;
            if (dashTimer > 0 && freezeTimer == 0)
                moveSpeed = 24;
            int goLeft = (GetAsyncKeyState('A') & 0x8000) || (GetAsyncKeyState(VK_LEFT) & 0x8000);
            int goRight = (GetAsyncKeyState('D') & 0x8000) || (GetAsyncKeyState(VK_RIGHT) & 0x8000);
            if (confuseTimer > 0)
            {
                int tmp = goLeft;
                goLeft = goRight;
                goRight = tmp;
            }
            if (goLeft)
            {
                denisX -= moveSpeed;
                denisDir = -1;
                isMoving = 1;
            }
            if (goRight)
            {
                denisX += moveSpeed;
                denisDir = 1;
                isMoving = 1;
            }
            if (((GetAsyncKeyState(VK_SHIFT) & 0x8000) || (GetAsyncKeyState('W') & 0x8000)) && dashCooldown == 0 && freezeTimer == 0)
            {
                dashTimer = 5;
                dashCooldown = cheatMode ? 8 : 25;
                playTone(900, 25, soundOn);
            }
            if (cartLoad >= 8 && denisX >= 490)
            {
                if ((GetAsyncKeyState('S') & 0x8000) || (GetAsyncKeyState(VK_SPACE) & 0x8000))
                {
                    int mult = (difficulty == 3) ? 4 : 2;
                    if (cheatMode || x5Buff > 0)
                        mult *= 5;
                    int bonus = cartLoad * mult;
                    score += bonus;
                    cartLoad = 0;
                    snprintf(flashText, sizeof(flashText), "—ƒ¿ÕŒ! +%d", bonus);
                    flashTimer = 20;
                    playTone(1100, 50, soundOn);
                    if (score > bestScore)
                    {
                        bestScore = score;
                        saveHighScore(bestScore);
                    }
                }
            }
        }
        else if (!settingsOpen && gameState == 2)
        {
            if (GetAsyncKeyState(VK_RETURN) & 0x8000)
            {
                if (!enterPressed)
                {
                    resetRound(itemX, itemY, itemType, COUNT, difficulty, score, lives, maxLives, cartLoad, coffeeBoost, dashTimer, attackTimer, denisX, denisDir, magnetBuff, shieldBuff, x5Buff, freezeTimer, fireRainTimer, confuseTimer);
                    gameState = 1;
                    playTone(950, 45, soundOn);
                    enterPressed = true;
                }
            }
            else
            {
                enterPressed = false;
            }
            if (GetAsyncKeyState(VK_BACK) & 0x8000)
            {
                gameState = 0;
                playTone(650, 30, soundOn);
            }
        }
        if (denisX < 75)
            denisX = 75;
        if (denisX > 555)
            denisX = 555;
        if (!settingsOpen)
        {
            if (flashTimer > 0)
                flashTimer--;
            if (coffeeBoost > 0)
                coffeeBoost--;
            if (dashTimer > 0)
                dashTimer--;
            if (dashCooldown > 0)
                dashCooldown--;
            if (magnetBuff > 0)
                magnetBuff--;
            if (shieldBuff > 0)
                shieldBuff--;
            if (x5Buff > 0)
                x5Buff--;
            if (freezeTimer > 0)
                freezeTimer--;
            if (fireRainTimer > 0)
                fireRainTimer--;
            if (confuseTimer > 0)
                confuseTimer--;
            if (gameState == 0)
            {
                for (int i = 0; i < COUNT; i++)
                {
                    itemY[i] += 2;
                    if (itemY[i] > 455)
                    {
                        itemY[i] = 20;
                        itemX[i] = rand() % 520 + 30;
                    }
                }
            }
            else if (gameState == 1)
            {
                int attackInterval = (difficulty == 0) ? 380 : ((difficulty == 1) ? 300 : ((difficulty == 2) ? 230 : 150));
                if (tick > 100 && tick % attackInterval == 0 && attackTimer == 0)
                {
                    attackTimer = 55;
                    targetX = denisX;
                }
                if (attackTimer > 0)
                {
                    attackTimer--;
                    if (attackTimer == 15)
                    {
                        playTone(300, 60, soundOn);
                        if (profType == 1)
                        {
                            fireRainTimer = 120;
                        }
                        if (!cheatMode && shieldBuff == 0 && abs(denisX - targetX) < 35)
                        {
                            lives--;
                            if (profType == 0)
                            {
                                freezeTimer = 50;
                                snprintf(flashText, sizeof(flashText), "«¿ÃŒ–Œ« ¿! -1");
                            }
                            else if (profType == 1)
                            {
                                cartLoad = (cartLoad >= 3) ? (cartLoad - 3) : 0;
                                snprintf(flashText, sizeof(flashText), "—√Œ–≈À» ƒŒÀ√»!");
                            }
                            else
                            {
                                confuseTimer = 110;
                                snprintf(flashText, sizeof(flashText), "’¿Œ— ”œ–¿¬À.!");
                            }
                            flashTimer = 22;
                            if (lives <= 0)
                            {
                                lives = 0;
                                gameState = 2;
                                playTone(200, 180, soundOn);
                            }
                        }
                    }
                }
                int cartX = denisX + 38 * denisDir;
                int baseSpeed = (difficulty == 0) ? 2 : ((difficulty == 1) ? 2 : ((difficulty == 2) ? 3 : 4));
                int maxSpeed = (difficulty == 0) ? 4 : ((difficulty == 1) ? 5 : ((difficulty == 2) ? 6 : 8));
                int speed = baseSpeed + (score / 18);
                if (speed > maxSpeed)
                    speed = maxSpeed;
                if (fireRainTimer > 0)
                    speed += 2;
                int scoreMult = (difficulty == 3) ? 2 : 1;
                if (cheatMode || x5Buff > 0)
                    scoreMult *= 5;
                int activeMagnet = (cheatMode || magnetBuff > 0);
                int activeShield = (cheatMode || shieldBuff > 0);
                for (int i = 0; i < COUNT; i++)
                {
                    itemY[i] += (itemType[i] == 0) ? 2 : speed;
                    if (itemType[i] == 4)
                    {
                        itemX[i] += (tick / 6) % 2 == 0 ? 1 : -1;
                    }
                    if (activeMagnet && itemType[i] >= 1 && itemType[i] <= 10 && itemY[i] > 230)
                    {
                        if (itemX[i] < cartX)
                            itemX[i] += 6;
                        else if (itemX[i] > cartX)
                            itemX[i] -= 6;
                    }
                    if (itemType[i] >= 1 && itemType[i] <= 10)
                    {
                        if (itemY[i] >= 400 && itemY[i] <= 448 && abs(itemX[i] - cartX) < 40)
                        {
                            if (itemType[i] >= 1 && itemType[i] <= 4)
                            {
                                int pts = 1 * scoreMult;
                                score += pts;
                                cartLoad++;
                                snprintf(flashText, sizeof(flashText), "+%d ƒŒÀ√!", pts);
                                flashTimer = 14;
                                playTone(700, 20, soundOn);
                            }
                            else if (itemType[i] == 5)
                            {
                                int pts = 5 * scoreMult;
                                score += pts;
                                if (cartLoad >= 2)
                                    cartLoad -= 2;
                                else
                                    cartLoad = 0;
                                snprintf(flashText, sizeof(flashText), "¿¬“ŒÃ¿“! +%d", pts);
                                flashTimer = 18;
                                playTone(1000, 35, soundOn);
                            }
                            else if (itemType[i] == 6)
                            {
                                if (coffeeBoost == 0)
                                {
                                    coffeeBoost = 180;
                                    snprintf(flashText, sizeof(flashText), " Œ‘≈ 6 —≈ !");
                                }
                                else
                                {
                                    int pts = 2 * scoreMult;
                                    score += pts;
                                    snprintf(flashText, sizeof(flashText), " Œ‘≈ ≈—“‹! +%d", pts);
                                }
                                flashTimer = 18;
                                playTone(850, 30, soundOn);
                            }
                            else if (itemType[i] == 7)
                            {
                                if (lives < maxLives)
                                    lives++;
                                int pts = 3 * scoreMult;
                                score += pts;
                                snprintf(flashText, sizeof(flashText), "+1 œŒœ€“ ¿!");
                                flashTimer = 18;
                                playTone(1200, 35, soundOn);
                            }
                            else if (itemType[i] == 8)
                            {
                                if (magnetBuff == 0)
                                {
                                    magnetBuff = 180;
                                    snprintf(flashText, sizeof(flashText), "Ã¿√Õ»“ 6 —≈ !");
                                }
                                else
                                {
                                    int pts = 3 * scoreMult;
                                    score += pts;
                                    snprintf(flashText, sizeof(flashText), "Ã¿√Õ»“ ≈—“‹! +%d", pts);
                                }
                                flashTimer = 20;
                                playTone(1150, 40, soundOn);
                            }
                            else if (itemType[i] == 9)
                            {
                                if (shieldBuff == 0)
                                {
                                    shieldBuff = 180;
                                    snprintf(flashText, sizeof(flashText), "Ÿ»“ 6 —≈ !");
                                }
                                else
                                {
                                    int pts = 3 * scoreMult;
                                    score += pts;
                                    snprintf(flashText, sizeof(flashText), "Ÿ»“ ≈—“‹! +%d", pts);
                                }
                                flashTimer = 20;
                                playTone(1050, 40, soundOn);
                            }
                            else if (itemType[i] == 10)
                            {
                                if (x5Buff == 0)
                                {
                                    x5Buff = 180;
                                    snprintf(flashText, sizeof(flashText), "x5 Õ¿ 6 —≈ !");
                                }
                                else
                                {
                                    int pts = 5 * scoreMult;
                                    score += pts;
                                    snprintf(flashText, sizeof(flashText), "x5 ≈—“‹! +%d", pts);
                                }
                                flashTimer = 20;
                                playTone(1300, 45, soundOn);
                            }
                            if (score > bestScore)
                            {
                                bestScore = score;
                                saveHighScore(bestScore);
                            }
                            itemY[i] = 20;
                            itemX[i] = rand() % 520 + 30;
                        }
                        else if (itemY[i] > 455)
                        {
                            if (!activeShield && itemType[i] >= 1 && itemType[i] <= 3)
                            {
                                lives--;
                                playTone(250, 45, soundOn);
                                if (lives <= 0)
                                {
                                    lives = 0;
                                    gameState = 2;
                                    playTone(180, 200, soundOn);
                                }
                            }
                            itemY[i] = 20;
                            itemX[i] = rand() % 520 + 30;
                        }
                    }
                    else
                    {
                        if (itemY[i] > 455)
                        {
                            itemY[i] = 20;
                            itemX[i] = rand() % 520 + 30;
                        }
                    }
                }
            }
        }
        drawScene(itemX, itemY, itemType, COUNT, variant, tick, denisX, denisDir, flashTimer, flashText, isMoving, score, bestScore, lives, cartLoad, coffeeBoost, dashTimer, attackTimer, targetX, soundOn, gameState, difficulty, settingsOpen, settingsCursor, speedLevel, profType, playerName, nameInputMode, nameBuffer, cheatMode, cheatInputMode, cheatBuffer, cheatError, resetDone, magnetBuff, shieldBuff, x5Buff, freezeTimer, fireRainTimer, confuseTimer);
        swapbuffers();
        tick++;
        delay(30);
    }
    closegraph();
    return 0;
}