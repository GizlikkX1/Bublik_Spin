#include "terminal.h"
#include "donut.h"

#include <cstdlib>
#include <csignal>
#include <thread>
#include <chrono>
#include <iostream>

namespace {

Donut* globalDonut = nullptr;

void cleanup(int) {
    terminal::showCursor();
    terminal::disableRawMode();
    std::exit(0);
}

}

int main() {
    std::signal(SIGINT, cleanup);
    std::signal(SIGTERM, cleanup);

    try {
        terminal::enableRawMode();
    } catch (...) {
    }

    terminal::hideCursor();
    terminal::clearScreen();

    Donut donut(terminal::getWidth(), terminal::getHeight());
    globalDonut = &donut;

    while (true) {
        terminal::moveCursorHome();
        std::cout << donut.renderFrame() << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(33));
    }

    return 0;
}
