// rankings.cpp - Animated robot-themed rankings display
#include <iostream>
#include <windows.h>
#include <conio.h>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include "rankings.h"
#include "constants.h"
#include "console_buffer.h"

using namespace std;

// Rankings-specific layout constants
const int DISPLAY_DURATION = 500;
const int RECORDS_PER_PAGE = 7;

// using ConsoleBuffer for all screen buffer operations

// Trophy ASCII art
const vector<string> goldTrophy = {
    "   _______   ",
    "  |       |  ",
    " (|   #1  |) ",
    "  |_______|  ",
    "     | |     ",
    "   __| |__   ",
    "  [       ]  ",
    " [_________] "
};

// ���{�b�gASCII�A�[�g
const vector<string> robotArt = {
    "   _______    ",
    "  [_______]   ",
    "  | @   @ |  ",
    "  |______ |  ",
    "  ||_|_|_||  ",
    "  |_______|  ",
    " /|       |] ",
    "/ | { * } | ]",
    "  |       |  ",
    "  |_______|  "
};


// Scan-line animation
void animateScanLineRankings() {
    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        for (int x = 0; x < SCREEN_WIDTH; x++) {
            int index = y * SCREEN_WIDTH + x;
            WORD originalAttr = ConsoleBuffer::buf[index].Attributes;
            ConsoleBuffer::buf[index].Attributes = COLOR_CYAN;
            if (y % 3 == 0) {
                ConsoleBuffer::Render();
                Sleep(5);
            }
            ConsoleBuffer::buf[index].Attributes = originalAttr;
        }
    }
    ConsoleBuffer::Render();
}

// �A�j���[�V�������ʁF�t�F�[�h�C��
void animateFadeInRankings() {
    for (int p = 0; p < 10; p++) {
        ConsoleBuffer::Clear();
        for (int y = 0; y < SCREEN_HEIGHT; y++) {
            for (int x = 0; x < SCREEN_WIDTH; x++) {
                if ((x + y) % 10 <= p) {
                    int index = y * SCREEN_WIDTH + x;
                    ConsoleBuffer::buf[index].Char.AsciiChar = ' ';
                    ConsoleBuffer::buf[index].Attributes = COLOR_WHITE;
                }
            }
        }
        ConsoleBuffer::Render();
        Sleep(50);
    }
}

// �A�j���[�V�������ʁF�e�L�X�g�^�C�s���O
void animateTypingTextRankings(int x, int y, const string& text, WORD color, int delay = 20) {
    for (size_t i = 0; i < text.length(); i++) {
        ConsoleBuffer::WriteString(x + i, y, string(1, text[i]), color);
        ConsoleBuffer::Render();
        Sleep(delay);
    }
}

// "rankings.txt"�t�@�C�����炷�ׂẴ��R�[�h��ǂݍ���
vector<PlayerRecord> LoadRankings() {
    vector<PlayerRecord> records;
    ifstream inFile("rankings.txt");
    if (inFile.is_open()) {
        string line;
        while (getline(inFile, line)) {
            if (line.empty()) continue;
            istringstream iss(line);
            PlayerRecord record;
            if (getline(iss, record.classCode, '\t') &&
                getline(iss, record.nickname, '\t') &&
                (iss >> record.score)) {
                records.push_back(record);
            }
        }
        inFile.close();
    }
    return records;
}

// �g�b�v�v���C���[�Z�N�V������`�悷��֐�
void drawTopPlayer(const PlayerRecord& player, int boardX, int boardWidth) {
    int topSectionHeight = 10;
    int topSectionY = 1;

    // �`�����s�I���Z�N�V�����̘g��`��
    ConsoleBuffer::DrawBorder(boardX, topSectionY, boardWidth, topSectionHeight, COLOR_YELLOW);

    // �`�����s�I���^�C�g��
    string championTitle = "CURRENT CHAMPION";
    ConsoleBuffer::WriteCentered(topSectionY + 1, championTitle, COLOR_YELLOW);

    // ��؂����`��
    ConsoleBuffer::DrawSeparator(boardX, topSectionY + 2, boardWidth, COLOR_YELLOW);

    // �`�����s�I������`��
    int nameX = boardX + 25;
    int infoY = topSectionY + 4;

    ConsoleBuffer::WriteString(nameX, infoY, "Player: " + player.nickname, COLOR_WHITE);
    ConsoleBuffer::WriteString(nameX, infoY + 1, "Class: " + player.classCode, COLOR_WHITE);
    ConsoleBuffer::WriteString(nameX, infoY + 2, "Score: " + to_string(player.score), COLOR_GREEN);

    // �`�����s�I���̉��ɋ��g���t�B�[��`��
    ConsoleBuffer::DrawAsciiArt(boardX + 5, infoY, goldTrophy, COLOR_YELLOW);
}

// �����L���O�{�[�h���v���C���[���R�[�h�ƃy�[�W�t���ŕ`�悷��֐�
void drawRankingBoard(const vector<PlayerRecord>& records, int currentPage) {
    // �w�b�_�[��`��

    // �X�R�A���ɕ��בւ��i�~���j
    vector<PlayerRecord> sortedRecords = records;
    sort(sortedRecords.begin(), sortedRecords.end(), [](const PlayerRecord& a, const PlayerRecord& b) {
        return a.score > b.score;
        });

    int boardWidth = 70;
    int boardX = (SCREEN_WIDTH - boardWidth) / 2;

    // ���R�[�h������ꍇ�A�g�b�v�v���C���[�Z�N�V������`��
    if (!sortedRecords.empty()) {
        drawTopPlayer(sortedRecords[0], boardX, boardWidth);
    }

    // �����L���O���X�g�̐ݒ�
    int rankingsListY = 12;
    int rankingsListHeight = 10;

    // �����L���O���X�g�̘g��`��
    ConsoleBuffer::DrawBorder(boardX, rankingsListY, boardWidth, rankingsListHeight, COLOR_CYAN);

    // ��w�b�_�[
    int rankColWidth = 8;
    int classColWidth = 15;
    int nameColWidth = 25;
    int scoreColWidth = 10;

    int headerY = rankingsListY + 1;
    int contentStartY = headerY + 2;

    ConsoleBuffer::WriteString(boardX + 2, headerY, "�����N", COLOR_CYAN);
    ConsoleBuffer::WriteString(boardX + rankColWidth, headerY, "�N���X�L��", COLOR_CYAN);
    ConsoleBuffer::WriteString(boardX + rankColWidth + classColWidth, headerY, "���O", COLOR_CYAN);
    ConsoleBuffer::WriteString(boardX + rankColWidth + classColWidth + nameColWidth, headerY, "�X�R�A", COLOR_CYAN);

    // �w�b�_�[��؂��
    ConsoleBuffer::DrawSeparator(boardX, headerY + 1, boardWidth, COLOR_CYAN);

    // �y�[�W�l�[�V�����v�Z
    int totalRecords = sortedRecords.size();
    int totalPages = (totalRecords + RECORDS_PER_PAGE - 1) / RECORDS_PER_PAGE;
    if (totalPages == 0) totalPages = 1; // ���R�[�h���Ȃ��Ă��Œ�1�y�[�W

    // ���݂̃y�[�W���L�����m�F
    currentPage = max(0, min(currentPage, totalPages - 1));

    // ���݂̃y�[�W�̃��R�[�h��\���i1�Ԗڂ̃��R�[�h�͂��łɏ㕔�ɕ\���j
    int startRecord = currentPage * RECORDS_PER_PAGE + 1; // +1��1�Ԗڂ̃��R�[�h���X�L�b�v
    int endRecord = min(startRecord + RECORDS_PER_PAGE, totalRecords);

    // �e�[�u���ŗ��p�\�ȍs�����v�Z
    int availableRows = rankingsListHeight - 4; // �w�b�_�[�Ƌ�؂���̃X�y�[�X

    for (int i = startRecord; i < endRecord; i++) {
        int tableRowIndex = i - startRecord;
        if (tableRowIndex >= availableRows) break; // �e�[�u������͂ݏo���Ȃ�

        int rowY = contentStartY + tableRowIndex;
        string rankStr = "#" + to_string(i + 1);

        ConsoleBuffer::WriteString(boardX + 2, rowY, rankStr, COLOR_WHITE);
        ConsoleBuffer::WriteString(boardX + rankColWidth, rowY, sortedRecords[i].classCode, COLOR_WHITE);
        ConsoleBuffer::WriteString(boardX + rankColWidth + classColWidth, rowY, sortedRecords[i].nickname, COLOR_WHITE);
        ConsoleBuffer::WriteString(boardX + rankColWidth + classColWidth + nameColWidth, rowY, to_string(sortedRecords[i].score), COLOR_GREEN);
    }

    // �����Ƀy�[�W�\���C���W�P�[�^��`��
    string pageIndicator = "Page " + to_string(currentPage + 1) + "/" + to_string(totalPages);
    ConsoleBuffer::WriteCentered(rankingsListY + rankingsListHeight - 1, pageIndicator, COLOR_GRAY);

    // ���{�b�g�}�X�R�b�g��`��
    ConsoleBuffer::DrawAsciiArt(SCREEN_WIDTH - 15, rankingsListY + 1, robotArt, COLOR_CYAN);

    // �t�b�^�[�w��
    string footerText = "UP/DOWN: �y�[�W | ENTER: ���j���[�ɖ߂�";
    ConsoleBuffer::WriteCentered(SCREEN_HEIGHT - 2, footerText, COLOR_WHITE);
}

// �A�j���[�V�����t���Ń����L���O��\�����郁�C���֐�
void ShowRankings() {
    // �O���t�B�b�N�p�R���\�[���ݒ�
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // �J�[�\�����\��
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    // �L�[�{�[�h�o�b�t�@���N���A
    while (_kbhit()) _getch();

    // �����L���O�ǂݍ���
    vector<PlayerRecord> records = LoadRankings();

    // �o�b�t�@�����������ď���
    ConsoleBuffer::Init();
    ConsoleBuffer::Clear();

    // �t�F�[�h�C���A�j���[�V�����ŊJ�n
    animateFadeInRankings();
    ConsoleBuffer::Clear();

    // �y�[�W�l�[�V�����ϐ�
    int currentPage = 0;

    // ���R�[�h���Ȃ��ꍇ
    if (records.empty()) {
        ConsoleBuffer::Clear();
        ConsoleBuffer::WriteCentered(10, "�����L���O���R�[�h������܂���I", COLOR_RED);
        ConsoleBuffer::WriteCentered(12, "�ŏ��̃n�C�X�R�A���l�����܂��傤�I", COLOR_YELLOW);
        ConsoleBuffer::DrawAsciiArt((SCREEN_WIDTH - robotArt[0].length()) / 2, 14, robotArt, COLOR_CYAN);
        ConsoleBuffer::Render();
    }
    else {
        // �y�[�W�l�[�V�����T�|�[�g�t���̃��C���f�B�X�v���C���[�v
        bool exitRankings = false;

        while (!exitRankings) {
            ConsoleBuffer::Clear();
            drawRankingBoard(records, currentPage);
            ConsoleBuffer::Render();

            // �L�[���͂�ҋ@
            if (_kbhit()) {
                int key = _getch();

                if (key == 224) { // ���L�[�v���t�B�b�N�X
                    key = _getch(); // ���ۂ̖��L�[���擾

                    // �y�[�W�l�[�V�����������v�Z
                    int totalRecords = records.size();
                    int totalPages = (totalRecords + RECORDS_PER_PAGE - 1) / RECORDS_PER_PAGE;
                    if (totalPages == 0) totalPages = 1;

                    if (key == 72) { // ����
                        currentPage = (currentPage - 1 + totalPages) % totalPages;
                    }
                    else if (key == 80) { // �����
                        currentPage = (currentPage + 1) % totalPages;
                    }
                }
                else if (key == 13) { // Enter�L�[
                    exitRankings = true;
                }
            }

            Sleep(50); // CPU�g�p����}���邽��
        }
    }

    // �J�[�\�����ĕ\��
    cursorInfo.bVisible = true;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    // ���̉�ʂ̂��߂ɃX�N���[�����N���A
    system("cls");
}