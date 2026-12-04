#ifndef LABGIT_MENU_H_
#define LABGIT_MENU_H_

#include "raylib.h"

constexpr int kmaxMenuButtons = 8;

typedef struct MenuButton {
    Rectangle   rect;
    Texture2D  *texNormal;
    Texture2D  *texHover;
    const char *label;
    float       hoverT; //RECOMMENDED 0-1
    bool        hovered;
    bool        focused;
} MenuButton;

typedef struct Menu {
    Texture2D  *background;
    Texture2D  *logo;
    bool        customLogo; //IF FALSE DRAWING PLACEHOLDER
    MenuButton  buttons[kmaxMenuButtons];
    int         buttonCount;
    int         focusedIndex;
    float       fadeIn; //RECOMMENDED 0-1
} Menu;

void InitMenu(Menu *m, Texture2D *bg, Texture2D *logo, bool customLogo);
void MenuAddButton(Menu *m, Rectangle rect,
                   Texture2D *normal, Texture2D *hover, const char *label);
int  UpdateMenu(Menu *m, float realDelta);
void DrawMenu(Menu *m);

#endif //LABGIT_MENU_H_