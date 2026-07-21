#ifndef TERMINAL_H
#define TERMINAL_H

#include <string>

namespace terminal {

void enableRawMode();
void disableRawMode();
void hideCursor();
void showCursor();
void clearScreen();
void moveCursorHome();
int getWidth();
int getHeight();

}

#endif
