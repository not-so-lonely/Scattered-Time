#include "menu.h"
#include "raymath.h"

void InitMenu(Menu *m, Texture2D *bg, Texture2D *logo, bool customLogo) {
    m->background = bg;
    m->logo = logo;
    m->customLogo = customLogo;
    m->buttonCount = 0;
    m->focusedIndex = 0;
    m->fadeIn = 0.0f;
}

void MenuAddButton(Menu *m, Rectangle rect,
                   Texture2D *normal, Texture2D *hover, const char *label) {
    if (m->buttonCount >= kmaxMenuButtons) return;
    MenuButton *b = &m->buttons[m->buttonCount++];
    b->rect = rect;
    b->texNormal = normal;
    b->texHover = hover;
    b->label = label;
    b->hoverT = 0.0f;
    b->hovered = false;
    b->focused = false;
}

int UpdateMenu(Menu *m, float realDelta) {
    if (m->fadeIn < 1.0f) {
        m->fadeIn += realDelta * 2.0f;
        if (m->fadeIn > 1.0f) m->fadeIn = 1.0f;
    }

    Vector2 mouse = GetMousePosition();
    int clicked = -1;
    bool anyHover = false;

    for (int i = 0; i < m->buttonCount; i++) {
        MenuButton *b = &m->buttons[i];
        b->hovered = CheckCollisionPointRec(mouse, b->rect);
        b->focused = (i == m->focusedIndex);
        if (b->hovered) anyHover = true;

        float target = (b->hovered || b->focused) ? 1.0f : 0.0f;
        b->hoverT += (target - b->hoverT) * realDelta * 12.0f;
        if (b->hoverT > 1.0f) b->hoverT = 1.0f;
        if (b->hoverT < 0.0f) b->hoverT = 0.0f;

        if (b->hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            clicked = i;
    }

    if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
        m->focusedIndex = (m->focusedIndex + 1) % m->buttonCount;
    if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))
        m->focusedIndex = (m->focusedIndex + m->buttonCount - 1) % m->buttonCount;
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER))
        clicked = m->focusedIndex;

    SetMouseCursor(anyHover ? MOUSE_CURSOR_POINTING_HAND : MOUSE_CURSOR_DEFAULT);

    return clicked;
}

void DrawMenu(Menu *m) {
    ClearBackground(BLACK);

    if (m->background && m->background->id) {
        Rectangle src = { 0, 0, (float)m->background->width, (float)m->background->height };
        Rectangle dst = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
        DrawTexturePro(*m->background, src, dst, (Vector2){0,0}, 0.0f, WHITE);
    }

    if (m->customLogo && m->logo && m->logo->id) {
        float lw = 500.0f, lh = 160.0f;
        Rectangle src = { 0, 0, (float)m->logo->width, (float)m->logo->height };
        Rectangle dst = { (GetScreenWidth()-lw)/2, GetScreenHeight()*0.12f, lw, lh };
        DrawTexturePro(*m->logo, src, dst, (Vector2){0,0}, 0.0f, WHITE);
    } else {
        const char *title = "SCATTERED TIME";
        int fs = 72;
        int tw = MeasureText(title, fs);
        DrawText(title, (GetScreenWidth()-tw)/2,
                 (int)(GetScreenHeight()*0.15f), fs, RAYWHITE);
    }

    for (int i = 0; i < m->buttonCount; i++) {
        MenuButton *b = &m->buttons[i];
        Texture2D *tex = (b->hoverT > 0.5f && b->texHover && b->texHover->id)
                         ? b->texHover : b->texNormal;

        Color tint = b->focused ? (Color){ 255, 255, 200, 255 } : WHITE;

        float scale = 1.0f + 0.05f * b->hoverT;
        Rectangle dr = {
            b->rect.x + b->rect.width  * (1.0f - scale) * 0.5f,
            b->rect.y + b->rect.height * (1.0f - scale) * 0.5f,
            b->rect.width  * scale,
            b->rect.height * scale
        };

        if (tex && tex->id) {
            Rectangle src = { 0, 0, (float)tex->width, (float)tex->height };
            DrawTexturePro(*tex, src, dr, (Vector2){0,0}, 0.0f, tint);
        } else {
            DrawRectangleRec(dr, DARKGREEN);
        }

        if (b->label) {
            int fs = 40;
            int tw = MeasureText(b->label, fs);
            DrawText(b->label,
                     (int)(dr.x + (dr.width  - tw) / 2.0f),
                     (int)(dr.y + (dr.height - fs) / 2.0f),
                     fs, RAYWHITE);
        }
    }

    if (m->fadeIn < 1.0f) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
                      Fade(BLACK, 1.0f - m->fadeIn));
    }
}