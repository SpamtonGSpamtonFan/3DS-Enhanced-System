
#ifndef THREE_DS_ES_UI_H
#define THREE_DS_ES_UI_H

#include <3ds.h>
#include <citro2d.h>
#include <stdbool.h>
#include <math.h>

#include "./features.h"

#define UI_BACKGROUND C2D_Color32(18, 30, 47, 255)
#define UI_PANEL      C2D_Color32(29, 47, 67, 255)
#define UI_PANEL_ALT  C2D_Color32(37, 59, 80, 255)
#define UI_ACCENT     C2D_Color32(69, 214, 200, 255)
#define UI_TEXT       C2D_Color32(242, 246, 252, 255)
#define UI_MUTED      C2D_Color32(158, 175, 191, 255)
#define UI_BORDER     C2D_Color32(54, 82, 103, 255)

static C3D_RenderTarget *ui_top_target = NULL;
static C3D_RenderTarget *ui_bottom_target = NULL;
static C2D_TextBuf ui_text_buffer = NULL;

static bool ui_initialized = false;
static float ui_animation_phase = 0.0f;
static int ui_selected_submenu = 0;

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
        x, y, 0.0f,
        scale, scale,
        color
    );
}

static void ui_draw_panel(
    float x,
    float y,
    float width,
    float height,
    u32 color
)
{
    C2D_DrawRectSolid(
        x, y, 0.0f,
        width, height,
        color
    );
}

static float ui_get_animation(void)
{
    return (sinf(ui_animation_phase) + 1.0f) * 0.5f;
}

static void ui_draw_top(int selected, bool feature_open)
{
    const ES_Feature *feature = es_feature_get(selected);

    if (feature == NULL)
        return;

    float pulse = ui_get_animation();

    C2D_TargetClear(ui_top_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_top_target);

    ui_draw_panel(16, 16, 368, 52, UI_PANEL);

    ui_draw_panel(
        16, 16,
        4.0f + pulse * 2.0f,
        52,
        UI_ACCENT
    );

    ui_draw_text(32, 23, 0.72f, UI_TEXT, "3DS-ES");
    ui_draw_text(32, 45, 0.36f, UI_MUTED, "ENHANCED SYSTEM");
    ui_draw_text(300, 30, 0.38f, UI_ACCENT, "VERSION 0.1.0");

    ui_draw_panel(16, 82, 368, 140, UI_PANEL);

    ui_draw_text(
        32, 96, 0.42f,
        UI_ACCENT,
        feature_open ? "FEATURE MENU" : "CURRENT SECTION"
    );

    ui_draw_text(
        32, 124, 0.65f,
        UI_TEXT,
        feature->name
    );

    ui_draw_text(
        32, 157, 0.43f,
        UI_MUTED,
        feature->description
    );

    ui_draw_panel(
        32, 193,
        120.0f + pulse * 70.0f,
        2,
        UI_ACCENT
    );

    ui_draw_text(
        32, 202, 0.34f,
        UI_MUTED,
        "Nintendo 2DS | Development Build"
    );
}

static void ui_draw_main_menu(int selected)
{
    float pulse = ui_get_animation();

    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(16, 12, 0.52f, UI_TEXT, "MAIN MENU");
    ui_draw_text(16, 34, 0.35f, UI_MUTED, "Choose a feature");

    for (int i = 0; i < FEATURE_COUNT; i++)
    {
        const ES_Feature *feature = es_feature_get(i);

        if (feature == NULL)
            continue;

        float y = 57.0f + (float)i * 29.0f;

        ui_draw_panel(
            12, y, 296, 25,
            i == selected ? UI_PANEL_ALT : UI_PANEL
        );

        if (i == selected)
        {
            ui_draw_panel(
                12, y,
                4.0f + pulse * 3.0f,
                25,
                UI_ACCENT
            );
        }

        ui_draw_text(
            24, y + 5, 0.39f,
            i == selected ? UI_ACCENT : UI_TEXT,
            feature->name
        );

        ui_draw_text(
            180, y + 6, 0.29f,
            UI_MUTED,
            feature->status
        );
    }

    ui_draw_panel(12, 235, 296, 2, UI_BORDER);
}

static void ui_draw_feature(int selected)
{
    const ES_Feature *feature = es_feature_get(selected);

    if (feature == NULL)
        return;

    float pulse = ui_get_animation();
    int count = es_submenu_count(selected);

    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(
        16, 12, 0.48f,
        UI_ACCENT,
        "FEATURE MENU"
    );

    ui_draw_text(
        16, 34, 0.35f,
        UI_MUTED,
        "Select an option"
    );

    for (int i = 0; i < count; i++)
    {
        const ES_SubmenuItem *item = es_submenu_get(selected, i);

        if (item == NULL)
            continue;

        float y = 57.0f + (float)i * 48.0f;

        ui_draw_panel(
            12, y, 296, 42,
            i == ui_selected_submenu ? UI_PANEL_ALT : UI_PANEL
        );

        if (i == ui_selected_submenu)
        {
            ui_draw_panel(
                12, y,
                4.0f + pulse * 3.0f,
                42,
                UI_ACCENT
            );
        }

        ui_draw_text(
            24, y + 6, 0.39f,
            i == ui_selected_submenu ? UI_ACCENT : UI_TEXT,
            item->name
        );

        ui_draw_text(
            24, y + 24, 0.29f,
            UI_MUTED,
            item->status
        );
    }

    ui_draw_panel(12, 211, 296, 2, UI_BORDER);

    ui_draw_text(
        16, 222, 0.35f,
        UI_ACCENT,
        "A: Open    B: Back"
    );
}

static inline void ui_set_submenu_selection(int selected)
{
    if (selected < 0)
        selected = 0;

    if (selected >= ES_SUBMENU_ITEM_COUNT)
        selected = ES_SUBMENU_ITEM_COUNT - 1;

    ui_selected_submenu = selected;
}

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

    ui_top_target = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    ui_bottom_target = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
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

static inline void ui_render(int selected, bool feature_open)
{
    if (!ui_initialized)
        return;

    if (!es_feature_is_valid(selected))
        selected = 0;

    C2D_TextBufClear(ui_text_buffer);

    ui_animation_phase += 0.045f;

    if (ui_animation_phase >= 6.2831853f)
        ui_animation_phase -= 6.2831853f;

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(selected, feature_open);

    if (feature_open)
        ui_draw_feature(selected);
    else
        ui_draw_main_menu(selected);

    C3D_FrameEnd(0);
}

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
