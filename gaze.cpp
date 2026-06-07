#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include "gaze.h"
#include "constants.h"
#include "console_buffer.h"

using namespace std;
extern int g_score;


// Game timing constants
const double GAME_DURATION = 30.0;
const double START_DELAY = 7.0;
const int SCORE_PER_CORRECT = SCORE_CORRECT;
const int PENALTY_PER_WRONG = -SCORE_WRONG;

// Arrow key aliases (for readability in this file)
const int ARROW_UP    = KEY_UP;
const int ARROW_DOWN  = KEY_DOWN;
const int ARROW_LEFT  = KEY_LEFT;
const int ARROW_RIGHT = KEY_RIGHT;

// ���{�b�g�F�����̕���
enum Direction {
    UP = 0,
    RIGHT,
    DOWN,
    LEFT
};

// �ڂ̐F�i��ԁj
enum EyeColor {
    NEUTRAL = 0,
    SUCCESS,
    FAILURE
};

// using ConsoleBuffer::buf for screen buffer operations

// ���ׂĂ�4�����̎����p�̃��{�b�g�̃e���v���[�g
// ���{�b�g�̊�e���v���[�g - ������
vector<string> robotFaceLeft = {
    "           +--------------------------------------+           ",
    "           |                                      |           ",
    "           |          +------------------+        |           ",
    "           |          |                  |        |           ",
    "  +--------+          |                  |        +-------+  ",
    "  |                   +------------------+                |  ",
    "  |         +---------------+    +---------------+        |  ",
    "  |         |               |    |               |        |  ",
    "  |         |@@@            |    |@@@            |        |  ",
    "  |         |@@@            |    |@@@            |        |  ",
    "  |         |               |    |               |        |  ",
    "  |         +---------------+    +---------------+        |  ",
    "  |                                                       |  ",
    "  |                         +----+                        |  ",
    "  |                         |    |                        |  ",
    "  |                         +----+                        |  ",
    "  |                                                       |  ",
    "  |              +----------------------------+           |  ",
    "  |              | | | | | | | | | | | | | | |            |  ",
    "  |              +----------------------------+           |  ",
    "  +-------------------------------------------------------+  "
};

// ���{�b�g�̊�e���v���[�g - �E����
vector<string> robotFaceRight = {
    "           +--------------------------------------+           ",
    "           |                                      |           ",
    "           |          +------------------+        |           ",
    "           |          |                  |        |           ",
    "  +--------+          |                  |        +-------+  ",
    "  |                   +------------------+                |  ",
    "  |         +---------------+    +---------------+        |  ",
    "  |         |               |    |               |        |  ",
    "  |         |            @@@|    |            @@@|        |  ",
    "  |         |            @@@|    |            @@@|        |  ",
    "  |         |               |    |               |        |  ",
    "  |         +---------------+    +---------------+        |  ",
    "  |                                                       |  ",
    "  |                         +----+                        |  ",
    "  |                         |    |                        |  ",
    "  |                         +----+                        |  ",
    "  |                                                       |  ",
    "  |              +----------------------------+           |  ",
    "  |              | | | | | | | | | | | | | | |            |  ",
    "  |              +----------------------------+           |  ",
    "  +-------------------------------------------------------+  "
};

// ���{�b�g�̊�e���v���[�g - �����
vector<string> robotFaceUp = {
    "           +--------------------------------------+           ",
    "           |                                      |           ",
    "           |          +------------------+        |           ",
    "           |          |                  |        |           ",
    "  +--------+          |                  |        +-------+  ",
    "  |                   +------------------+                |  ",
    "  |         +---------------+    +---------------+        |  ",
    "  |         |      @@@      |    |      @@@      |        |  ",
    "  |         |               |    |               |        |  ",
    "  |         |               |    |               |        |  ",
    "  |         |               |    |               |        |  ",
    "  |         +---------------+    +---------------+        |  ",
    "  |                                                       |  ",
    "  |                         +----+                        |  ",
    "  |                         |    |                        |  ",
    "  |                         +----+                        |  ",
    "  |                                                       |  ",
    "  |              +----------------------------+           |  ",
    "  |              | | | | | | | | | | | | | | |            |  ",
    "  |              +----------------------------+           |  ",
    "  +-------------------------------------------------------+  "
};

// ���{�b�g�̊�e���v���[�g - ������
vector<string> robotFaceDown = {
    "           +--------------------------------------+           ",
    "           |                                      |           ",
    "           |          +------------------+        |           ",
    "           |          |                  |        |           ",
    "  +--------+          |                  |        +-------+  ",
    "  |                   +------------------+                |  ",
    "  |         +---------------+    +---------------+        |  ",
    "  |         |               |    |               |        |  ",
    "  |         |               |    |               |        |  ",
    "  |         |               |    |               |        |  ",
    "  |         |      @@@      |    |      @@@      |        |  ",
    "  |         +---------------+    +---------------+        |  ",
    "  |                                                       |  ",
    "  |                         +----+                        |  ",
    "  |                         |    |                        |  ",
    "  |                         +----+                        |  ",
    "  |                                                       |  ",
    "  |              +----------------------------+           |  ",
    "  |              | | | | | | | | | | | | | | |            |  ",
    "  |              +----------------------------+           |  ",
    "  +-------------------------------------------------------+  "
};

// ���W�Ńo�b�t�@�ɕ�������������ފ֐�
void writeBufferString(int x, int y, const string& text, WORD color) {
    for (size_t i = 0; i < text.length(); i++) {
        if (x + i < SCREEN_WIDTH && y < SCREEN_HEIGHT) {
            int index = y * SCREEN_WIDTH + x + i;
            if (index < ConsoleBuffer::buf.size()) {
                ConsoleBuffer::buf[index].Char.AsciiChar = text[i];
                ConsoleBuffer::buf[index].Attributes = color;
            }
        }
    }
}

// ���ʂȖڂ̐F���l�����ĕ�������o�b�t�@�ɏ������ފ֐�
void writeRobotFaceString(int x, int y, const string& text, WORD baseColor, WORD pupilColor) {
    for (size_t i = 0; i < text.length(); i++) {
        if (x + i < SCREEN_WIDTH && y < SCREEN_HEIGHT) {
            int index = y * SCREEN_WIDTH + x + i;
            if (index < ConsoleBuffer::buf.size()) {
                ConsoleBuffer::buf[index].Char.AsciiChar = text[i];
                // '@'�L���̏ꍇ�͖ڂ̐F���g�p�A����ȊO�̓x�[�X�J���[���g�p
                ConsoleBuffer::buf[index].Attributes = (text[i] == '@') ? pupilColor : baseColor;
            }
        }
    }
}

// ���������Ńo�b�t�@�ɕ�������������ފ֐��i���������j
void updateBufferLine(int y, const string& text, WORD color = COLOR_WHITE) {
    int startX = max(0, (SCREEN_WIDTH - static_cast<int>(text.length())) / 2);
    writeBufferString(startX, y, text, color);
}

// �ڂ̐F���l���������������ŕ�������������ފ֐�
void updateRobotFaceLine(int y, const string& text, WORD baseColor, WORD pupilColor) {
    int startX = max(0, (SCREEN_WIDTH - static_cast<int>(text.length())) / 2);
    writeRobotFaceString(startX, y, text, baseColor, pupilColor);
}

// Background dot-pattern
void drawBackground() {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            int index = y * SCREEN_WIDTH + x;
            if ((x % 8 == 0 && y % 4 == 0) || (x % 8 == 4 && y % 4 == 2)) {
                ConsoleBuffer::buf[index].Char.AsciiChar = '.';
                ConsoleBuffer::buf[index].Attributes = 8; // �ÊD�F
            }
            else {
                ConsoleBuffer::buf[index].Char.AsciiChar = ' ';
                ConsoleBuffer::buf[index].Attributes = COLOR_WHITE;
            }
        }
    }
}

// �o�b�t�@�̃N���A�i�w�i��`��j
void clearBufferGaze() {
    drawBackground();
}

// ��ʗh��G�t�F�N�g�i�Ԉ�����񓚎��̃G�t�F�N�g�j
void shakeScreen(bool shake) {
    // �o�b�t�@�T�C�Y���������`�F�b�N
    if (ConsoleBuffer::buf.size() % 2 != 0) {
        // �����ɂ��邽�߂�1�v�f�ǉ�
        ConsoleBuffer::buf.resize(ConsoleBuffer::buf.size() + 1);
        ConsoleBuffer::buf.back().Char.AsciiChar = ' ';
        ConsoleBuffer::buf.back().Attributes = 15;
    }
    COORD bufferSize = { SCREEN_WIDTH, SCREEN_HEIGHT };
    COORD bufferCoord = { 0, 0 };

    if (shake) {
        // �h����ʂ̂��߂̃����_���I�t�Z�b�g
        bufferCoord.X = (rand() % 3) - 1; // -1����1�܂�
        bufferCoord.Y = (rand() % 3) - 1; // -1����1�܂�
    }

    SMALL_RECT writeRegion = {
        (SHORT)bufferCoord.X,
        (SHORT)bufferCoord.Y,
        (SHORT)(SCREEN_WIDTH - 1 + bufferCoord.X),
        (SHORT)(SCREEN_HEIGHT - 1 + bufferCoord.Y)
    };

    WriteConsoleOutputA(GetStdHandle(STD_OUTPUT_HANDLE), ConsoleBuffer::buf.data(), bufferSize, { 0, 0 }, &writeRegion);
}

// �����̕����Ɋ�Â��ă��{�b�g�̊��`�悷��֐�
void drawRobotFace(Direction dir, EyeColor eyeColor) {
    // �����̕����Ɋ�Â��ă��{�b�g�̃e���v���[�g��I��
    vector<string> robotFace;
    switch (dir) {
    case UP:    robotFace = robotFaceUp;    break;
    case RIGHT: robotFace = robotFaceRight; break;
    case DOWN:  robotFace = robotFaceDown;  break;
    case LEFT:  robotFace = robotFaceLeft;  break;
    default:    robotFace = robotFaceUp;    break; // �f�t�H���g�͏����
    }

    // �ڂ̐F������
    WORD pupilColor = COLOR_CYAN;
    if (eyeColor == SUCCESS)
        pupilColor = COLOR_GREEN;
    else if (eyeColor == FAILURE)
        pupilColor = COLOR_RED;

    // �ڂ̐F���l�����ăo�b�t�@�Ɋ�e���v���[�g���o��
    for (size_t i = 0; i < robotFace.size(); i++) {
        updateRobotFaceLine(static_cast<int>(i + 1), robotFace[i], COLOR_WHITE, pupilColor);
    }
}

// �Ή���������̃L�[�������`�F�b�N����֐�
bool checkKeyMatch(int keyCode, Direction dir) {
    switch (dir) {
    case UP:    return keyCode == ARROW_UP;
    case RIGHT: return keyCode == ARROW_RIGHT;
    case DOWN:  return keyCode == ARROW_DOWN;
    case LEFT:  return keyCode == ARROW_LEFT;
    default:    return false;
    }
}

// �����𕶎���ɕϊ��i�f�o�b�O�p�A�K�v�ɉ����āj
string directionToString(Direction dir) {
    switch (dir) {
    case UP:    return "UP";
    case RIGHT: return "RIGHT";
    case DOWN:  return "DOWN";
    case LEFT:  return "LEFT";
    default:    return "UNKNOWN";
    }
}

// "Robot Gaze Game"�̃��C���֐�
void robotGazeGame() {
    srand(static_cast<unsigned int>(time(0)));

    // �R���\�[���E�B���h�E�̐ݒ�
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
    SMALL_RECT windowSize = { 0, 0, SCREEN_WIDTH - 1, SCREEN_HEIGHT - 1 };
    SetConsoleWindowInfo(console, TRUE, &windowSize);
    COORD bufferSize = { SCREEN_WIDTH, SCREEN_HEIGHT };
    SetConsoleScreenBufferSize(console, bufferSize);

    // �o�b�t�@�����������ăJ�[�\�����\����
    ConsoleBuffer::Init();
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(console, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(console, &cursorInfo);

    // �Q�[����Ԃ̏�����
    int score = 0;
    Direction currentDirection = static_cast<Direction>(rand() % 4);
    EyeColor currentEyeColor = NEUTRAL;
    bool wrongAnswer = false;
    bool directionChanged = true;

    // �Q�[���J�n�O�̃J�E���g�_�E��
    for (int i = static_cast<int>(START_DELAY); i > 0; i--) {
        clearBufferGaze();
        updateBufferLine(8, "���{�b�g�Q�[��", COLOR_YELLOW);
        updateBufferLine(10, "�Q�[���J�n�܂�: " + to_string(i), COLOR_WHITE);
        updateBufferLine(12, "���{�b�g�̖ڂ̈ʒu�ɍ��킹�Ė��L�[�������Ă��������I", COLOR_WHITE);
        updateBufferLine(14, "�����̊m�F:", COLOR_WHITE);
        updateBufferLine(15, "�� = ��  �� = ��  �� = ��  �E = ��", COLOR_CYAN);
        updateBufferLine(17, "����: +10�_ (�΂̖�)", COLOR_GREEN);
        updateBufferLine(18, "�s����: -10�_ (�Ԃ̖�)", COLOR_RED);
        ConsoleBuffer::Render();
        Sleep(1000);
    }

    // ���C���Q�[�����[�v
    double startTime = clock() / static_cast<double>(CLOCKS_PER_SEC);
    double currentTime = 0;
    while (true) {
        currentTime = clock() / static_cast<double>(CLOCKS_PER_SEC) - startTime;
        double remainingTime = max(0.0, GAME_DURATION - currentTime);
        if (remainingTime <= 0)
            break;

        clearBufferGaze();
        if (directionChanged || wrongAnswer) {
            currentEyeColor = NEUTRAL;
            directionChanged = false;
            wrongAnswer = false;
        }

        // ���{�b�g�̊��`��
        drawRobotFace(currentDirection, currentEyeColor);
        updateBufferLine(SCREEN_HEIGHT - 2, "Score: " + to_string(score), COLOR_YELLOW);
        updateBufferLine(SCREEN_HEIGHT - 1, "Time: " + to_string(static_cast<int>(remainingTime)), COLOR_YELLOW);
        ConsoleBuffer::Render();

        // �L�[�{�[�h���͂̏���
        if (_kbhit()) {
            int ch = _getch();
            if (ch == 224) { // ���L�[�̃v���t�B�b�N�X
                ch = _getch();
                if (checkKeyMatch(ch, currentDirection)) {
                    score += SCORE_PER_CORRECT;
                    currentEyeColor = SUCCESS;
                    drawRobotFace(currentDirection, currentEyeColor);
                    updateBufferLine(SCREEN_HEIGHT - 3, "�����I +10�_", COLOR_GREEN);
                    ConsoleBuffer::Render();
                    Sleep(500);
                    Direction newDirection;
                    do {
                        newDirection = static_cast<Direction>(rand() % 4);
                    } while (newDirection == currentDirection);
                    currentDirection = newDirection;
                    directionChanged = true;
                }
                else {
                    score = max(0, score - PENALTY_PER_WRONG);
                    currentEyeColor = FAILURE;
                    wrongAnswer = true;
                    drawRobotFace(currentDirection, currentEyeColor);
                    updateBufferLine(SCREEN_HEIGHT - 3, "�s�����I -10�_", COLOR_RED);
                    ConsoleBuffer::Render();
                    shakeScreen(5);
                }
            }
        }
        Sleep(50); // CPU�g�p���ߖ�̂��߂̏������x��
    }
    g_score += score;


    // �Q�[���I�����
    clearBufferGaze();
    updateBufferLine(10, "���E���h�I���I", COLOR_WHITE);
    updateBufferLine(12, "�ŏI�X�R�A: " + to_string(score), COLOR_YELLOW);
    updateBufferLine(14, "Enter�L�[�Ŏ���...", COLOR_WHITE);
    ConsoleBuffer::Render();
    while (_getch() != 13) {}
    cursorInfo.bVisible = true;
    SetConsoleCursorInfo(console, &cursorInfo);
    while (_kbhit()) { _getch(); }
    system("cls");
}