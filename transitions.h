#pragma once
#include <windows.h>
#include <chrono>
#include <thread>

void FadeOut(int duration_ms = 500, int steps = 10);
void FadeIn(int duration_ms = 500, int steps = 10);