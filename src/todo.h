
#ifndef THREE_DS_ES_TODO_H
#define THREE_DS_ES_TODO_H

#include "ui.h"
#include "features.h"

/* =========================================================
   TODO SETTINGS
   ========================================================= */

#define TODO_ROW_HEIGHT 29
#define TODO_FIRST_ROW_Y 57
#define TODO_VISIBLE_ROWS 5

#define TODO_ROW_COUNT 36

/* =========================================================
   TOTAL PROJECT PROGRESS
   ========================================================= */

static int todo_get_total_progress(void)
{
    int total_progress = 0;
    int total_items = 0;

    for (int feature = 0; feature < FEATURE_COUNT; feature++)
    {
        int count = es_submenu_count(feature);

        for (int item = 0; item < count; item++)
        {
            total_progress +=
                es_submenu_get_progress(feature, item);

            total_items++;
        }
    }

    if (total_items <= 0)
        return 0;

    return total_progress / total_items;
}

/* =========================================================
   ROW TO FEATURE LOOKUP
   ========================================================= */

static int todo_get_row_feature(int row)
{
    if (row < 0 || row >= TODO_ROW_COUNT)
        return -1;

    int current_row = 0;

    for (int feature = 0; feature < FEATURE_COUNT; feature++)
    {
        if (row == current_row)
            return feature;

        current_row++;

        int count = es_submenu_count(feature);

        if (row < current_row + count)
            return feature;

        current_row += count;
    }

    return -1;
}

/* =========================================================
   ROW TO SUBMENU LOOKUP
   ========================================================= */

static int todo_get_row_submenu(int row)
{
    if (row < 0 || row >= TODO_ROW_COUNT)
        return -1;

    int current_row = 0;

    for (int feature = 0; feature < FEATURE_COUNT; feature++)
    {
        if (row == current_row)
            return -1;

        current_row++;

        int count = es_submenu_count(feature);

        if (row < current_row + count)
            return row - current_row;

        current_row += count;
    }

    return -1;
}

/* =========================================================
   FEATURE STATUS
   ========================================================= */

static const char *todo_get_feature_status(int feature_id)
{
    if (!es_feature_is_valid(feature_id))
        return "Planned";

    return es_progress_get_status(
        es_feature_get_progress(feature_id)
    );
}

/* =========================================================
   CHECKBOX DRAWING
   ========================================================= */

static void todo_draw_checkbox(
    float x,
    float y,
    bool completed
)
{
    ui_draw_rounded_panel(
        x, y, 13, 13, 3,
        completed ? C2D_Color32(55, 180, 105, 255)
                  : UI_PANEL_ALT
    );

    if (completed)
    {
        ui_draw_text(
            x + 2, y - 1, 0.31f,
            C2D_Color32(255, 255, 255, 255),
            "X"
        );
    }
    else
    {
        ui_draw_rounded_panel(
            x + 2, y + 2, 9, 9, 2,
            UI_BORDER
        );
    }
}

/* =========================================================
   DRAW TODO ROW
   ========================================================= */

static void todo_draw_row(
    int row,
    int selected,
    int screen_row
)
{
    int feature_id = todo_get_row_feature(row);
    int submenu_id = todo_get_row_submenu(row);

    if (!es_feature_is_valid(feature_id))
        return;

    float y =
        TODO_FIRST_ROW_Y +
        (float)screen_row * TODO_ROW_HEIGHT;

    bool is_selected = row == selected;

    /* -----------------------------------------------------
       MAIN FEATURE ROW
       ----------------------------------------------------- */

    if (submenu_id < 0)
    {
        const ES_Feature *feature =
            es_feature_get(feature_id);

        if (feature == NULL)
            return;

        int progress =
            es_feature_get_progress(feature_id);

        const char *status =
            es_progress_get_status(progress);

        ui_draw_rounded_panel(
            10, y, 300, 26, 5,
            is_selected ? UI_PANEL_ALT : UI_PANEL
        );

        ui_draw_text(
            17, y + 3, 0.39f,
            is_selected ? UI_ACCENT : UI_TEXT,
            feature->name
        );

        ui_draw_text(
            17, y + 16, 0.27f,
            ui_get_status_color(status),
            ui_get_status_text(status)
        );

        ui_draw_progress_bar(
            213, y + 17, 58, 4,
            progress
        );

        char value[8];

        snprintf(
            value,
            sizeof(value),
            "%d%%",
            progress
        );

        ui_draw_text(
            276, y + 10, 0.30f,
            UI_TEXT,
            value
        );
    }

    /* -----------------------------------------------------
       SUBMENU ROW
       ----------------------------------------------------- */

    else
    {
        const ES_SubmenuItem *item =
            es_submenu_get(feature_id, submenu_id);

        if (item == NULL)
            return;

        int progress =
            es_submenu_get_progress(
                feature_id,
                submenu_id
            );

        bool completed =
            es_submenu_is_completed(
                feature_id,
                submenu_id
            );

        const char *status =
            es_progress_get_status(progress);

        ui_draw_rounded_panel(
            17, y, 293, 26, 5,
            is_selected ? UI_PANEL_ALT : UI_PANEL
        );

        todo_draw_checkbox(
            23, y + 6,
            completed
        );

        ui_draw_text(
            42, y + 3, 0.34f,
            is_selected ? UI_ACCENT : UI_TEXT,
            item->name
        );

        ui_draw_text(
            42, y + 16, 0.25f,
            ui_get_status_color(status),
            ui_get_status_text(status)
        );

        ui_draw_progress_bar(
            213, y + 17, 58, 4,
            progress
        );

        char value[8];

        snprintf(
            value,
            sizeof(value),
            "%d%%",
            progress
        );

        ui_draw_text(
            276, y + 10, 0.30f,
            UI_TEXT,
            value
        );
    }
}

/* =========================================================
   TODO SCREEN RENDERING
   ========================================================= */

static void ui_render_todo(int selected, int scroll)
{
    if (!ui_initialized)
        return;

    if (selected < 0)
        selected = 0;

    if (selected >= TODO_ROW_COUNT)
        selected = TODO_ROW_COUNT - 1;

    if (scroll < 0)
        scroll = 0;

    int max_scroll =
        TODO_ROW_COUNT - TODO_VISIBLE_ROWS;

    if (max_scroll < 0)
        max_scroll = 0;

    if (scroll > max_scroll)
        scroll = max_scroll;

    C2D_TextBufClear(ui_text_buffer);

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    /* =====================================================
       TOP SCREEN
       ===================================================== */

    C2D_TargetClear(
        ui_top_target,
        UI_BACKGROUND
    );

    C2D_SceneBegin(ui_top_target);

    ui_draw_top_layers();

    ui_draw_rounded_panel(
        16, 12, 368, 54, 8,
        UI_PANEL
    );

    ui_draw_rounded_panel(
        16, 12, 6, 54, 3,
        UI_ACCENT
    );

    ui_draw_text(
        32, 19, 0.78f,
        UI_TEXT,
        "3DS-ES"
    );

    ui_draw_text(
        32, 44, 0.40f,
        UI_MUTED,
        "DEVELOPER BUILD"
    );

    ui_draw_rounded_panel(
        322, 20, 52, 26, 6,
        UI_PANEL_ALT
    );

    ui_draw_text(
        328, 26, 0.43f,
        UI_ACCENT,
        UI_VERSION
    );

    ui_draw_rounded_panel(
        16, 101, 368, 112, 9,
        UI_PANEL
    );

    ui_draw_text(
        32, 115, 0.45f,
        UI_ACCENT,
        "DEVELOPMENT OVERVIEW"
    );

    ui_draw_text(
        32, 145, 0.76f,
        UI_TEXT,
        "DEV TO-DO"
    );

    ui_draw_text(
        32, 181, 0.40f,
        UI_MUTED,
        "All features and development tasks"
    );

    ui_draw_text(
        32, 220, 0.36f,
        UI_MUTED,
        "Nintendo 2DS | Developer Build"
    );

    /* =====================================================
       BOTTOM SCREEN
       ===================================================== */

    C2D_TargetClear(
        ui_bottom_target,
        UI_BACKGROUND
    );

    C2D_SceneBegin(ui_bottom_target);

    int total_progress =
        todo_get_total_progress();

    ui_draw_text(
        13, 5, 0.50f,
        UI_TEXT,
        "PROJECT PROGRESS"
    );

    char total_text[16];

    snprintf(
        total_text,
        sizeof(total_text),
        "%d%%",
        total_progress
    );

    ui_draw_text(
        266, 5, 0.43f,
        UI_ACCENT,
        total_text
    );

    ui_draw_progress_bar(
        13, 27, 294, 7,
        total_progress
    );

    ui_draw_text(
        13, 39, 0.30f,
        UI_MUTED,
        "CATEGORY / SUBCATEGORY"
    );

    for (int i = 0; i < TODO_VISIBLE_ROWS; i++)
    {
        int row = scroll + i;

        if (row >= TODO_ROW_COUNT)
            break;

        todo_draw_row(
            row,
            selected,
            i
        );
    }

    ui_draw_rounded_panel(
        12, 207, 296, 2, 1,
        UI_BORDER
    );

    ui_draw_text(
        15, 216, 0.33f,
        UI_MUTED,
        "A: Toggle task     UP / DOWN: Scroll"
    );

    ui_draw_text(
        15, 229, 0.28f,
        UI_MUTED,
        "B: Back"
    );

    C3D_FrameEnd(0);
}

#endif
