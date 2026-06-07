#define CONIOEX
#include "Input.h"
#include <iostream>
#include <fstream>
#include <conio.h>
#include <windows.h>

// ��ʂ��N���A����⏕�֐�
void ClearScreenInput() {
    system("cls");
}

// �v���C���[�̋L�^�� "rankings.txt" �ɕۑ�����֐�
void SavePlayerRecord(const PlayerRecord& record) {
    std::ofstream outFile("rankings.txt", std::ios::app);
    if (outFile.is_open()) {
        outFile << record.classCode << "\t" << record.nickname << "\t" << record.score << "\n";
        outFile.close();
    }
    else {
        std::cerr << "�����L���O�̃t�@�C�����J���̂Ɏ��s���܂����I\n";
    }
}

// ���v�X�R�A��\�����A�v���C���[�̏�����͂��ĕۑ�����֐�
void ShowPlayerInputScreen(int score) {
    ClearScreenInput();
    int startX = 10;
    int startY = 3;

    // ��ʏ㕔�ɍ��v�X�R�A��\��
    gotoxy(startX, startY);
    std::cout << "===== �Q�[���I���I =====";
    gotoxy(startX, startY + 1);
    std::cout << "���v�X�R�A: " << score;

    // ���͗p�̕ϐ�
    std::string classCode;
    std::string nickname;

    // �N���X�L���̓���
    gotoxy(startX, startY + 3);
    std::cout << "�N���X�L������͂��Ă�������: ";
    while (true) {
        char ch = _getch();
        if (ch == '\r') { // Enter�L�[�œ��͏I��
            break;
        }
        else if (ch == '\b') { // �o�b�N�X�y�[�X
            if (!classCode.empty()) {
                classCode.pop_back();
                std::cout << "\b \b";
            }
        }
        else if (classCode.size() < 20) {
            classCode.push_back(ch);
            std::cout << ch;
        }
    }

    // ���O�i�j�b�N�l�[���j�̓���
    gotoxy(startX, startY + 5);
    std::cout << "���O�i�j�b�N�l�[���j����͂��Ă�������: ";
    while (true) {
        char ch = _getch();
        if (ch == '\r') {
            break;
        }
        else if (ch == '\b') {
            if (!nickname.empty()) {
                nickname.pop_back();
                std::cout << "\b \b";
            }
        }
        else if (nickname.size() < 20) {
            nickname.push_back(ch);
            std::cout << ch;
        }
    }

    // �v���C���[�̋L�^���쐬���A�t�@�C���ɕۑ�
    PlayerRecord record = { classCode, nickname, score };
    SavePlayerRecord(record);

    gotoxy(startX, startY + 7);
    std::cout << "\n���ʂ��ۑ�����܂����B������ɂ� Enter �������Ă�������...";
    while (_getch() != '\r') {
        // Enter�L�[��҂�
    }
}
