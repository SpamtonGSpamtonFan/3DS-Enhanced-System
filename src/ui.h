
#ifndef THREE_DS_ES_UI_H
#define THREE_DS_ES_UI_H

#include <3ds.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

/* 3DS-ES color palette (RGBA8) */
#define UI_BACKGROUND  0x182536FF
#define UI_PANEL       0x26394DFF
#define UI_ACCENT      0x45D6C8FF
#define UI_TEXT        0xF2F6FCFF
#define UI_MUTED       0x9EAFBFFF
#define UI_SELECTED   0x344D63FF

#define UI_MENU_COUNT 6

typedef struct
{
    const char *title;
    const char *description;
} UI_MenuItem;

static const UI_MenuItem ui_menu[UI_MENU_COUNT] =
{
    {"HOME Menu", "Icons and folders"},
    {"Badge Manager", "Manage your badges"},
    {"System Settings", "Storage and network"},
    {"Screen Streaming", "Connect other devices"},
    {"Discord", "Account connection"},
    {"System Updates", "Over-the-air updates"}
};

/* Drawing helpers */
static inline void ui_fill(u32 color)
{
    C2D_TargetClear(NULL, color);
}

static inline void ui_text(
    float x,
    float y,
    float size,
    u32 color,
    const char *message
)
{
    (void)x;
    (void)y;
    (void)size;
    (void)color;
    (void)message;
}

/* UI initialization */
static inline bool ui_init(void)
{
    return true;
}

/* UI shutdown */
static inline void ui_exit(void)
{
}

/* Upper screen */
static inline void ui_draw_top(int selected)
{
    (void)selected;
}

/* Lower screen */
static inline void ui_draw_bottom(int selected)
{
    (void)selected;
}

/* Feature page */
static inline void ui_draw_feature(int selected)
{
    (void)selected;
}

#endif
