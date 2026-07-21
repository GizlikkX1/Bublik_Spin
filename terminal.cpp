#include "terminal.h"

#include <iostream>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#endif

namespace terminal {

namespace {

bool rawModeEnabled = false;

#ifdef _WIN32
HANDLE hStdin = INVALID_HANDLE_VALUE;
HANDLE hStdout = INVALID_HANDLE_VALUE;
DWORD originalConsoleModeInput = 0;
DWORD originalConsoleModeOutput = 0;

void enableRawModeWin() {
    hStdin = GetStdHandle(STD_INPUT_HANDLE);
    hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hStdin == INVALID_HANDLE_VALUE || hStdout == INVALID_HANDLE_VALUE) {
        throw std::runtime_error("Failed to get console handles");
    }
    if (!GetConsoleMode(hStdin, &originalConsoleModeInput) ||
        !GetConsoleMode(hStdout, &originalConsoleModeOutput)) {
        throw std::runtime_error("Failed to get console mode");
    }
    DWORD newInputMode = originalConsoleModeInput & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT | ENABLE_PROCESSED_INPUT);
    if (!SetConsoleMode(hStdin, newInputMode)) {
        throw std::runtime_error("Failed to set input console mode");
    }
    DWORD newOutputMode = originalConsoleModeOutput | ENABLE_VIRTUAL_TERMINAL_PROCESSING | DISABLE_NEWLINE_AUTO_RETURN;
    SetConsoleMode(hStdout, newOutputMode);
    rawModeEnabled = true;
}

void disableRawModeWin() {
    if (rawModeEnabled) {
        if (hStdin != INVALID_HANDLE_VALUE) {
            SetConsoleMode(hStdin, originalConsoleModeInput);
        }
        if (hStdout != INVALID_HANDLE_VALUE) {
            SetConsoleMode(hStdout, originalConsoleModeOutput);
        }
        rawModeEnabled = false;
    }
}

#else
termios originalTermios;

void enableRawModeUnix() {
    if (tcgetattr(STDIN_FILENO, &originalTermios) == -1) {
        throw std::runtime_error("Failed to get terminal attributes");
    }
    termios raw = originalTermios;
    cfmakeraw(&raw);
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) {
        throw std::runtime_error("Failed to set raw mode");
    }
    rawModeEnabled = true;
}

void disableRawModeUnix() {
    if (rawModeEnabled) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &originalTermios);
        rawModeEnabled = false;
    }
}
#endif
}

void enableRawMode() {
#ifdef _WIN32
    enableRawModeWin();
#else
    enableRawModeUnix();
#endif
}

void disableRawMode() {
#ifdef _WIN32
    disableRawModeWin();
#else
    disableRawModeUnix();
#endif
}

void hideCursor() {
    std::cout << "\033[?25l" << std::flush;
}

void showCursor() {
    std::cout << "\033[?25h" << std::flush;
}

void clearScreen() {
    std::cout << "\033[2J" << std::flush;
}

void moveCursorHome() {
#ifdef _WIN32
    COORD pos = {0, 0};
    SetConsoleCursorPosition(hStdout, pos);
#else
    std::cout << "\033[H" << std::flush;
#endif
}

int getWidth() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        return csbi.srWindow.Right - csbi.srWindow.Left + 1;
    }
    return 80;
#else
    winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        return ws.ws_col;
    }
    return 80;
#endif
}

int getHeight() {
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        return csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
    return 24;
#else
    winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
        return ws.ws_row;
    }
    return 24;
#endif
}

}
