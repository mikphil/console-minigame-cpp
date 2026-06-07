// result.cpp - Final score display and grade screen
#include "result.h"
#include "constants.h"
#include <iostream>
#include <string>

extern int g_score;

static void drawCentered(int y, const std::string& text) {
    int x = (SCREEN_WIDTH - (int)text.size()) / 2;
    if (x < 0) x = 0;
    gotoxy(x, y);
    std::cout << text;
}

static char scoreGrade(int score) {
    if (score >= 2000) return 'S';
    if (score >= 1500) return 'A';
    if (score >= 1000) return 'B';
    if (score >= 500)  return 'C';
    return 'D';
}

void InitResult() {
    clrscr();
}

void FinalizeResult() {
    g_score = 0; // reset for replay
}

void UpdateResult() {
    if (IsKeyRelease(PPK_ENTER)) {
        SetScene(SCENE_TITLE);
    }
}

void DrawResult() {
    textcolor(LIGHTCYAN);
    drawCentered(5, "===========================");
    drawCentered(6, "      GAME  COMPLETE!      ");
    drawCentered(7, "===========================");

    textcolor(YELLOW);
    drawCentered(10, "FINAL SCORE: " + std::to_string(g_score));

    char grade = scoreGrade(g_score);
    textcolor(LIGHTGREEN);
    drawCentered(12, std::string("GRADE:  ") + grade);

    textcolor(WHITE);
    drawCentered(15, "S >= 2000   A >= 1500   B >= 1000   C >= 500   D < 500");
    drawCentered(18, "Press ENTER to return to title");
    textcolor(WHITE);
}
