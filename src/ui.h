
#ifndef THREE_DS_ES_UI_H
#define THREE_DS_ES_UI_H

#include <3ds.h>
#include <citro2d.h>
#include <stdbool.h>
#include <stddef.h>
#include <math.h>

#define UI_MENU_COUNT 6

/* 3DS-ES color palette */
#define UI_BACKGROUND C2D_Color32(18, 30, 47, 255)
#define UI_PANEL      C2D_Color32(29, 47, 67, 255)
#define UI_PANEL_ALT  C2D_Color32(37, 59, 80, 255)
#define UI_ACCENT     C2D_Color32(69, 214, 200, 255)
#define UI_TEXT       C2D_Color32(242, 246, 252, 255)
#define UI_MUTED      C2D_Color32(158, 175, 191, 255)
#define UI_BORDER     C2D_Color32(54, 82, 103, 255)

typedef struct
{
    const char *title;
    const char *description;
    const char *detail;
} UI_MenuItem;

static const UI_MenuItem ui_menu[UI_MENU_COUNT] =
{
    {
        "HOME Menu",
        "Icons and folders",
        "Improve HOME Menu icon limits and folder handling."
    },
    {
        "Badge Manager",
        "Manage your badges",
        "Manage larger badge collections and more badge designs."
    },
    {
        "System Settings",
        "Storage and network",
        "Display storage sizes and manage saved proxy profiles."
    },
    {
        "Screen Streaming",
        "Connect other devices",
        "Explore wireless screen streaming to other devices."
    },
    {
        "Discord",
        "Account connection",
        "Plan a secure connection using official Discord OAuth."
    },
    {
        "System Updates",
        "Over-the-air updates",
        "Check for verified 3DS-ES updates."
    }
};

/* Rendering resources */
static C3D_RenderTarget *ui_top_target = NULL;
static C3D_RenderTarget *ui_bottom_target = NULL;
static C2D_TextBuf ui_text_buffer = NULL;

static bool ui_initialized = false;
static float ui_animation_phase = 0.0f;

/* Draw text using the system font. */
static void ui_draw_text(
    float x,
    float y,
    float scale,
    u32 color,
    const char *message
)
{
    if (message == NULL || ui_text_buffer == NULL)
        return;

    C2D_Text text = {0};

    const char *result = C2D_TextParse(
        &text,
        ui_text_buffer,
        message
    );

    if (result == NULL || *result != '\0')
        return;

    C2D_TextOptimize(&text);

    C2D_DrawText(
        &text,
        C2D_WithColor,
        x,
        y,
        0.0f,
        scale,
        scale,
        color
    );
}

/* Draw a filled rectangle. */
static void ui_draw_panel(
    float x,
    float y,
    float width,
    float height,
    u32 color
)
{
    C2D_DrawRectSolid(
        x,
        y,
        0.0f,
        width,
        height,
        color
    );
}

/* Calculate the animation intensity. */
static float ui_get_animation(void)
{
    return (sinf(ui_animation_phase) + 1.0f) * 0.5f;
}

/* Draw the upper screen. */
static void ui_draw_top(int selected, bool feature_open)
{
    float pulse = ui_get_animation();

    C2D_TargetClear(ui_top_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_top_target);

    /* Header */
    ui_draw_panel(16, 16, 368, 52, UI_PANEL);

    ui_draw_panel(
        16, 16, 4.0f + pulse * 2.0f, 52,
        UI_ACCENT
    );

    ui_draw_text(
        32, 23, 0.72f,
        UI_TEXT,
        "3DS-ES"
    );

    ui_draw_text(
        32, 45, 0.36f,
        UI_MUTED,
        "ENHANCED SYSTEM"
    );

    ui_draw_text(
        300, 30, 0.38f,
        UI_ACCENT,
        "VERSION 0.1.0"
    );

    /* Main information panel */
    ui_draw_panel(16, 82, 368, 140, UI_PANEL);

    ui_draw_text(
        32, 96, 0.42f,
        UI_ACCENT,
        feature_open ? "FEATURE INFORMATION" : "CURRENT SECTION"
    );

    ui_draw_text(
        32, 124, 0.65f,
        UI_TEXT,
        ui_menu[selected].title
    );

    ui_draw_text(
        32, 157, 0.43f,
        UI_MUTED,
        ui_menu[selected].description
    );

    /* Animated selection indicator */
    ui_draw_panel(
        32, 193,
        120.0f + pulse * 70.0f,
        2,
        UI_ACCENT
    );

    ui_draw_text(
        32, 202, 0.34f,
        UI_MUTED,
        "Nintendo 2DS | 3DS-ES Development Build"
    );
}

/* Draw the lower-screen main menu. */
static void ui_draw_bottom(int selected)
{
    float pulse = ui_get_animation();

    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(
        16, 12, 0.52f,
        UI_TEXT,
        "MAIN MENU"
    );

    ui_draw_text(
        16, 34, 0.35f,
        UI_MUTED,
        "Choose a feature"
    );

    for (int i = 0; i < UI_MENU_COUNT; i++)
    {
        float y = 57.0f + (float)i * 29.0f;

        if (i == selected)
        {
            /* Selected card */
            ui_draw_panel(
                12, y, 296, 25,
                UI_PANEL_ALT
            );

            /* Animated turquoise selection bar */
            ui_draw_panel(
                12,
                y,
                4.0f + pulse * 3.0f,
                25,
                UI_ACCENT
            );

            /* Subtle animated accent line */
            ui_draw_panel(
                20,
                y + 23,
                35.0f + pulse * 35.0f,
                1,
                UI_ACCENT
            );
        }
        else
        {
            ui_draw_panel(
                12, y, 296, 25,
                UI_PANEL
            );
        }

        ui_draw_text(
            24,
            y + 5,
            0.39f,
            (i == selected) ? UI_ACCENT : UI_TEXT,
            ui_menu[i].title
        );

        ui_draw_text(
            180,
            y + 6,
            0.29f,
            UI_MUTED,
            ui_menu[i].description
        );
    }

    ui_draw_panel(
        12, 235, 296, 2,
        UI_BORDER
    );
}

/* Draw a feature information page. */
static void ui_draw_feature(int selected)
{
    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(
        16, 14, 0.48f,
        UI_ACCENT,
        "FEATURE INFORMATION"
    );

    ui_draw_panel(
        12, 48, 296, 150,
        UI_PANEL
    );

    ui_draw_text(
        24, 62, 0.48f,
        UI_TEXT,
        ui_menu[selected].title
    );

    ui_draw_text(
        24, 92, 0.36f,
        UI_MUTED,
        ui_menu[selected].description
    );

    ui_draw_panel(
        24, 120, 272, 2,
        UI_BORDER
    );

    ui_draw_text(
        24, 137, 0.34f,
        UI_TEXT,
        ui_menu[selected].detail
    );

    ui_draw_text(
        24, 180, 0.32f,
        UI_MUTED,
        "Feature not implemented yet."
    );

    ui_draw_text(
        16, 213, 0.35f,
        UI_ACCENT,
        "Press B to return"
    );
}

/* Initialize the graphical interface. */
static inline bool ui_init(void)
{
    if (ui_initialized)
        return true;

    if (!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE))
        return false;

    if (!C2D_Init(C2D_DEFAULT_MAX_OBJECTS))
    {
        C3D_Fini();
        return false;
    }

    C2D_Prepare();

    ui_top_target = C2D_CreateScreenTarget(
        GFX_TOP,
        GFX_LEFT
    );

    ui_bottom_target = C2D_CreateScreenTarget(
        GFX_BOTTOM,
        GFX_LEFT
    );

    ui_text_buffer = C2D_TextBufNew(2048);

    if (
        ui_top_target == NULL ||
        ui_bottom_target == NULL ||
        ui_text_buffer == NULL
    )
    {
        if (ui_text_buffer != NULL)
            C2D_TextBufDelete(ui_text_buffer);

        ui_text_buffer = NULL;
        ui_top_target = NULL;
        ui_bottom_target = NULL;

        C2D_Fini();
        C3D_Fini();

        return false;
    }

    ui_initialized = true;

    return true;
}

/* Render both screens. */
static inline void ui_render(int selected, bool feature_open)
{
    if (!ui_initialized)
        return;

    if (selected < 0)
        selected = 0;

    if (selected >= UI_MENU_COUNT)
        selected = UI_MENU_COUNT - 1;

    C2D_TextBufClear(ui_text_buffer);

    ui_animation_phase += 0.045f;

    if (ui_animation_phase >= 6.2831853f)
        ui_animation_phase -= 6.2831853f;

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(selected, feature_open);

    if (feature_open)
    {
        ui_draw_feature(selected);
    }
    else
    {
        ui_draw_bottom(selected);
    }

    C3D_FrameEnd(0);
}

/* Shut down the graphical interface. */
static inline void ui_exit(void)
{
    if (!ui_initialized)
        return;

    C2D_TextBufDelete(ui_text_buffer);

    ui_text_buffer = NULL;
    ui_top_target = NULL;
    ui_bottom_target = NULL;

    C2D_Fini();
    C3D_Fini();

    ui_initialized = false;
}

#endif
