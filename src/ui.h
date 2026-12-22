
#ifndef THREE_DS_ES_UI_H
#define THREE_DS_ES_UI_H

#include <3ds.h>
#include <citro2d.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "./features.h"
#include "./pet.h"
#include "./changelog.h"

/* =========================================================
   COLORS AND SETTINGS
   ========================================================= */

#define UI_BACKGROUND C2D_Color32(12, 23, 39, 255)
#define UI_PANEL C2D_Color32(25, 43, 64, 255)
#define UI_PANEL_ALT C2D_Color32(36, 65, 91, 255)
#define UI_ACCENT C2D_Color32(65, 180, 255, 255)
#define UI_ACCENT_DARK C2D_Color32(27, 105, 175, 255)
#define UI_TEXT C2D_Color32(242, 247, 255, 255)
#define UI_MUTED C2D_Color32(170, 192, 214, 255)
#define UI_BORDER C2D_Color32(48, 83, 117, 255)
#define UI_GREEN C2D_Color32(75, 215, 145, 255)
#define UI_ORANGE C2D_Color32(255, 181, 75, 255)

#define UI_VERSION "v0.4.0"

#define UI_MAIN_VISIBLE_ITEMS 4
#define UI_MAIN_ROW_HEIGHT 38

/* Compact submenu layout: supports up to five entries. */
#define UI_SUBMENU_CARD_Y 48
#define UI_SUBMENU_ROW_HEIGHT 33
#define UI_SUBMENU_CARD_HEIGHT 30

#define UI_CHANGELOG_VISIBLE_LINES 7
#define UI_CHANGELOG_LINE_LENGTH 46
#define UI_CHANGELOG_LINE_HEIGHT 16

/* =========================================================
   GLOBAL UI STATE
   ========================================================= */

static C3D_RenderTarget *ui_top_target = NULL;
static C3D_RenderTarget *ui_bottom_target = NULL;
static C2D_TextBuf ui_text_buffer = NULL;

static bool ui_initialized = false;
static int ui_selected_submenu = 0;

static bool ui_submenu_enabled[FEATURE_COUNT]
                              [ES_SUBMENU_ITEM_COUNT] = {0};

/* =========================================================
   TEXT
   ========================================================= */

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

/* =========================================================
   SHAPES
   ========================================================= */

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

static void ui_draw_rounded_panel(
    float x,
    float y,
    float width,
    float height,
    float radius,
    u32 color
)
{
    if (width <= 0.0f || height <= 0.0f)
        return;

    if (radius < 1.0f)
        radius = 1.0f;

    if (radius > height / 2.0f)
        radius = height / 2.0f;

    if (radius > width / 2.0f)
        radius = width / 2.0f;

    ui_draw_panel(
        x + radius, y,
        width - radius * 2.0f, height,
        color
    );

    ui_draw_panel(
        x, y + radius,
        width, height - radius * 2.0f,
        color
    );

    C2D_DrawCircleSolid(
        x + radius, y + radius, 0.0f,
        radius, color
    );

    C2D_DrawCircleSolid(
        x + width - radius, y + radius, 0.0f,
        radius, color
    );

    C2D_DrawCircleSolid(
        x + radius, y + height - radius, 0.0f,
        radius, color
    );

    C2D_DrawCircleSolid(
        x + width - radius, y + height - radius, 0.0f,
        radius, color
    );
}

/* =========================================================
   PROGRESS BAR
   ========================================================= */

static void ui_draw_progress_bar(
    float x,
    float y,
    float width,
    float height,
    int progress
)
{
    if (progress < 0)
        progress = 0;

    if (progress > 100)
        progress = 100;

    ui_draw_rounded_panel(
        x, y, width, height, height / 2.0f,
        C2D_Color32(12, 26, 43, 255)
    );

    float filled_width =
        width * ((float)progress / 100.0f);

    if (filled_width > 0.0f)
    {
        ui_draw_rounded_panel(
            x, y, filled_width, height,
            height / 2.0f,
            UI_ACCENT
        );
    }
}

/* =========================================================
   STATUS
   ========================================================= */

static u32 ui_get_status_color(const char *status)
{
    if (status == NULL)
        return UI_MUTED;

    if (
        strcmp(status, "Finished") == 0 ||
        strcmp(status, "Complete") == 0
    )
        return UI_GREEN;

    if (
        strcmp(status, "In Progress") == 0 ||
        strcmp(status, "In Development") == 0
    )
        return UI_ACCENT;

    return UI_ORANGE;
}

static const char *ui_get_status_text(const char *status)
{
    if (status == NULL)
        return "PLANNED";

    if (
        strcmp(status, "Finished") == 0 ||
        strcmp(status, "Complete") == 0
    )
        return "FINISHED";

    if (
        strcmp(status, "In Progress") == 0 ||
        strcmp(status, "In Development") == 0
    )
        return "IN PROGRESS";

    return "PLANNED";
}

/* =========================================================
   SUBMENU SWITCHES
   ========================================================= */

static inline bool ui_submenu_is_enabled(
    int feature_id,
    int item_id
)
{
    if (!es_feature_is_valid(feature_id))
        return false;

    if (
        item_id < 0 ||
        item_id >= es_submenu_count(feature_id)
    )
        return false;

    return ui_submenu_enabled[feature_id][item_id];
}

static inline void ui_submenu_set_enabled(
    int feature_id,
    int item_id,
    bool enabled
)
{
    const ES_SubmenuItem *item =
        es_submenu_get(feature_id, item_id);

    if (item == NULL)
        return;

    if (
        item->status != NULL &&
        strcmp(item->status, "Planned") == 0
    )
    {
        ui_submenu_enabled[feature_id][item_id] = false;
        return;
    }

    ui_submenu_enabled[feature_id][item_id] = enabled;
}

static inline void ui_submenu_toggle(
    int feature_id,
    int item_id
)
{
    if (!es_feature_is_valid(feature_id))
        return;

    if (
        item_id < 0 ||
        item_id >= es_submenu_count(feature_id)
    )
        return;

    ui_submenu_set_enabled(
        feature_id,
        item_id,
        !ui_submenu_enabled[feature_id][item_id]
    );
}

static inline int ui_submenu_toggle_get_hit(
    int touch_x,
    int touch_y
)
{
    for (int i = 0; i < ES_SUBMENU_ITEM_COUNT; i++)
    {
        int top =
            UI_SUBMENU_CARD_Y +
            i * UI_SUBMENU_ROW_HEIGHT;

        if (
            touch_x >= 263 &&
            touch_x <= 304 &&
            touch_y >= top + 5 &&
            touch_y <= top + 25
        )
            return i;
    }

    return -1;
}

/* Compatibility functions */

static inline bool ui_feature_is_enabled(int feature_id)
{
    (void)feature_id;
    return false;
}

static inline void ui_feature_set_enabled(
    int feature_id,
    bool enabled
)
{
    (void)feature_id;
    (void)enabled;
}

static inline void ui_feature_toggle(int feature_id)
{
    (void)feature_id;
}

static inline bool ui_feature_toggle_hit(
    int touch_x,
    int touch_y,
    int scroll_offset
)
{
    (void)touch_x;
    (void)touch_y;
    (void)scroll_offset;
    return false;
}

static inline int ui_feature_toggle_get_hit(
    int touch_x,
    int touch_y,
    int scroll_offset
)
{
    (void)touch_x;
    (void)touch_y;
    (void)scroll_offset;
    return -1;
}

/* =========================================================
   TOGGLE DRAWING
   ========================================================= */

static void ui_draw_toggle(
    float x,
    float y,
    bool enabled,
    bool available
)
{
    u32 background;

    if (!available)
        background = C2D_Color32(65, 73, 83, 255);
    else if (enabled)
        background = UI_GREEN;
    else
        background = C2D_Color32(75, 91, 108, 255);

    ui_draw_rounded_panel(
        x, y, 34, 18, 9,
        background
    );

    float circle_x =
        enabled ? x + 25.0f : x + 9.0f;

    C2D_DrawCircleSolid(
        circle_x, y + 9.0f, 0.1f,
        6.0f, UI_TEXT
    );
}

/* =========================================================
   TOP SCREEN BACKGROUND
   ========================================================= */

static void ui_draw_top_layers(void)
{
    ui_draw_panel(0, 0, 400, 240, UI_BACKGROUND);

    ui_draw_panel(
        0, 70, 400, 8,
        C2D_Color32(17, 40, 67, 255)
    );

    ui_draw_panel(
        0, 78, 400, 6,
        C2D_Color32(20, 50, 82, 255)
    );

    ui_draw_panel(
        0, 84, 400, 5,
        C2D_Color32(23, 60, 98, 255)
    );

    ui_draw_panel(
        0, 89, 400, 4,
        C2D_Color32(25, 69, 111, 255)
    );

    ui_draw_panel(0, 73, 18, 5, UI_ACCENT_DARK);
    ui_draw_panel(26, 81, 12, 4, UI_ACCENT_DARK);
    ui_draw_panel(54, 74, 8, 4, UI_ACCENT);
    ui_draw_panel(88, 85, 16, 4, UI_ACCENT_DARK);
    ui_draw_panel(132, 74, 12, 5, UI_ACCENT_DARK);
    ui_draw_panel(180, 82, 10, 4, UI_ACCENT);
    ui_draw_panel(225, 73, 18, 5, UI_ACCENT_DARK);
    ui_draw_panel(280, 83, 12, 4, UI_ACCENT_DARK);
    ui_draw_panel(330, 74, 14, 5, UI_ACCENT);
    ui_draw_panel(370, 82, 18, 4, UI_ACCENT_DARK);
}

/* =========================================================
   TOP SCREEN
   ========================================================= */

static void ui_draw_top(int selected, bool feature_open)
{
    const ES_Feature *feature =
        es_feature_get(selected);

    C2D_TargetClear(ui_top_target, UI_BACKGROUND);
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

    ui_draw_text(32, 19, 0.78f, UI_TEXT, "3DS-ES");
    ui_draw_text(32, 44, 0.40f, UI_MUTED, "ENHANCED SYSTEM");

    ui_draw_rounded_panel(
        322, 20, 52, 26, 6,
        UI_PANEL_ALT
    );

    ui_draw_text(328, 26, 0.43f, UI_ACCENT, UI_VERSION);

    ui_draw_rounded_panel(
        16, 101, 368, 112, 9,
        UI_PANEL
    );

    if (feature != NULL)
    {
        ui_draw_text(
            32, 114, 0.45f,
            UI_ACCENT,
            feature_open ? "FEATURE MENU" : "MAIN MENU"
        );

        ui_draw_text(
            32, 140, 0.72f,
            UI_TEXT,
            feature->name
        );

        ui_draw_text(
            32, 178, 0.42f,
            UI_MUTED,
            feature->description
        );
    }

    ui_draw_text(
        32, 220, 0.36f,
        UI_MUTED,
        "Nintendo 3DS | Developer Build"
    );
}

/* =========================================================
   MAIN MENU CARDS
   ========================================================= */

static void ui_draw_feature_card(
    int feature_id,
    int row,
    int selected
)
{
    const ES_Feature *feature =
        es_feature_get(feature_id);

    if (feature == NULL)
        return;

    float y =
        58.0f + (float)row * UI_MAIN_ROW_HEIGHT;

    bool is_selected = feature_id == selected;

    ui_draw_rounded_panel(
        12, y, 296, 34, 6,
        is_selected ? UI_PANEL_ALT : UI_PANEL
    );

    if (is_selected)
    {
        ui_draw_rounded_panel(
            12, y + 5, 4, 24, 2,
            UI_ACCENT
        );
    }

    ui_draw_text(
        23, y + 3, 0.42f,
        is_selected ? UI_ACCENT : UI_TEXT,
        feature->name
    );

    ui_draw_text(
        23, y + 19, 0.31f,
        ui_get_status_color(feature->status),
        ui_get_status_text(feature->status)
    );

    int progress = es_feature_get_progress(feature_id);

    ui_draw_progress_bar(
        174, y + 23, 92, 5,
        progress
    );

    char progress_text[8];

    snprintf(
        progress_text,
        sizeof(progress_text),
        "%d%%",
        progress
    );

    ui_draw_text(
        270, y + 17, 0.34f,
        UI_TEXT,
        progress_text
    );
}

static void ui_draw_main_menu(
    int selected,
    int scroll_offset
)
{
    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(16, 8, 0.62f, UI_TEXT, "MAIN MENU");

    ui_draw_text(
        16, 34, 0.40f,
        UI_MUTED,
        "Features and development progress"
    );

    for (int row = 0; row < UI_MAIN_VISIBLE_ITEMS; row++)
    {
        int feature_id = scroll_offset + row;

        if (feature_id >= FEATURE_COUNT)
            break;

        ui_draw_feature_card(
            feature_id,
            row,
            selected
        );
    }

    ui_draw_rounded_panel(
        12, 216, 296, 2, 1,
        UI_BORDER
    );

    ui_draw_text(
        16, 220, 0.32f,
        UI_MUTED,
        "A: Open | Y: To-Do"
    );

    ui_draw_text(
        16, 231, 0.32f,
        UI_ACCENT,
        "SELECT: Changelog"
    );
}

/* =========================================================
   SUBMENU CARDS
   ========================================================= */

static void ui_draw_submenu_card(
    int feature_id,
    int item_id,
    int selected_item
)
{
    const ES_SubmenuItem *item =
        es_submenu_get(feature_id, item_id);

    if (item == NULL)
        return;

    float y =
        UI_SUBMENU_CARD_Y +
        (float)item_id * UI_SUBMENU_ROW_HEIGHT;

    bool is_selected = item_id == selected_item;

    ui_draw_rounded_panel(
        12, y,
        296, UI_SUBMENU_CARD_HEIGHT,
        6,
        is_selected ? UI_PANEL_ALT : UI_PANEL
    );

    if (is_selected)
    {
        ui_draw_rounded_panel(
            12, y + 5, 3, 20, 2,
            UI_ACCENT
        );
    }

    ui_draw_text(
        22, y + 2, 0.37f,
        is_selected ? UI_ACCENT : UI_TEXT,
        item->name
    );

    ui_draw_text(
        22, y + 17, 0.28f,
        ui_get_status_color(item->status),
        ui_get_status_text(item->status)
    );

    int progress =
        es_submenu_get_progress(feature_id, item_id);

    ui_draw_progress_bar(
        145, y + 21, 65, 4,
        progress
    );

    char progress_text[8];

    snprintf(
        progress_text,
        sizeof(progress_text),
        "%d%%",
        progress
    );

    ui_draw_text(
        214, y + 14, 0.30f,
        UI_TEXT,
        progress_text
    );

    bool available =
        item->status != NULL &&
        strcmp(item->status, "Planned") != 0;

    ui_draw_toggle(
        264, y + 6,
        ui_submenu_is_enabled(feature_id, item_id),
        available
    );
}

/* =========================================================
   FEATURE MENU
   ========================================================= */

static void ui_draw_feature(int selected)
{
    const ES_Feature *feature =
        es_feature_get(selected);

    if (feature == NULL)
        return;

    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(16, 5, 0.55f, UI_ACCENT, "FEATURE MENU");

    ui_draw_text(
        16, 27, 0.38f,
        UI_MUTED,
        feature->name
    );

    int count = es_submenu_count(selected);

    for (int i = 0; i < count; i++)
    {
        ui_draw_submenu_card(
            selected,
            i,
            ui_selected_submenu
        );
    }

    ui_draw_rounded_panel(
        12, 216, 296, 2, 1,
        UI_BORDER
    );

    ui_draw_text(
        16, 225, 0.32f,
        UI_MUTED,
        "Touch / A: Open or Switch | B: Back"
    );
}

/* =========================================================
   CHANGELOG: VERSION LOOKUP
   ========================================================= */

/*
 * Changelog data is stored oldest to newest.
 * The UI displays newest to oldest.
 */

static const ES_ChangelogEntry *ui_changelog_get(int index)
{
    int count = es_changelog_count();

    if (index < 0 || index >= count)
        return NULL;

    return es_changelog_get(count - 1 - index);
}

/* =========================================================
   CHANGELOG: TOP SCREEN
   ========================================================= */

static void ui_draw_changelog_top(int version_index)
{
    const ES_ChangelogEntry *entry =
        ui_changelog_get(version_index);

    C2D_TargetClear(ui_top_target, UI_BACKGROUND);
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

    ui_draw_text(32, 19, 0.78f, UI_TEXT, "3DS-ES");

    ui_draw_text(
        32, 44, 0.40f,
        UI_MUTED,
        "DEVELOPMENT HISTORY"
    );

    ui_draw_rounded_panel(
        16, 101, 368, 112, 9,
        UI_PANEL
    );

    ui_draw_text(
        32, 114, 0.45f,
        UI_ACCENT,
        "CHANGELOG"
    );

    if (entry != NULL)
    {
        ui_draw_text(
            32, 140, 0.80f,
            UI_TEXT,
            entry->version
        );

        ui_draw_text(
            32, 174, 0.43f,
            UI_MUTED,
            entry->title
        );

        ui_draw_text(
            32, 195, 0.38f,
            UI_MUTED,
            entry->date
        );
    }

    ui_draw_text(
        32, 220, 0.36f,
        UI_MUTED,
        "Nintendo 3DS | Development Archive"
    );
}

/* =========================================================
   CHANGELOG: DETAIL LINE RENDERING
   ========================================================= */

static int ui_changelog_draw_wrapped(
    const char *source,
    int scroll_offset,
    int visible_lines,
    float start_y
)
{
    if (source == NULL)
        return 0;

    char line[UI_CHANGELOG_LINE_LENGTH + 1];

    int source_pos = 0;
    int logical_line = 0;
    int drawn_lines = 0;

    while (source[source_pos] != '\0')
    {
        int length = 0;

        while (
            source[source_pos] != '\0' &&
            source[source_pos] != '\n' &&
            length < UI_CHANGELOG_LINE_LENGTH
        )
        {
            line[length++] = source[source_pos++];
        }

        line[length] = '\0';

        if (source[source_pos] == '\n')
            source_pos++;

        if (
            logical_line >= scroll_offset &&
            drawn_lines < visible_lines
        )
        {
            if (length > 0)
            {
                ui_draw_text(
                    17,
                    start_y +
                        (float)drawn_lines *
                        UI_CHANGELOG_LINE_HEIGHT,
                    0.36f,
                    UI_TEXT,
                    line
                );
            }

            drawn_lines++;
        }

        logical_line++;

        if (drawn_lines >= visible_lines)
            break;
    }

    return logical_line;
}

/* =========================================================
   CHANGELOG: BOTTOM SCREEN
   ========================================================= */

static void ui_draw_changelog(
    int version_index,
    int detail_scroll
)
{
    const ES_ChangelogEntry *entry =
        ui_changelog_get(version_index);

    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(
        16, 7, 0.58f,
        UI_ACCENT,
        "CHANGELOG"
    );

    if (entry == NULL)
    {
        ui_draw_text(
            16, 60, 0.45f,
            UI_TEXT,
            "No changelog entry available."
        );

        return;
    }

    char version_label[48];

    snprintf(
        version_label,
        sizeof(version_label),
        "%s  |  %s",
        entry->version,
        entry->date
    );

    ui_draw_text(
        16, 29, 0.39f,
        UI_MUTED,
        version_label
    );

    ui_draw_rounded_panel(
        12, 50, 296, 25, 6,
        UI_PANEL
    );

    ui_draw_text(
        20, 56, 0.38f,
        UI_ACCENT,
        entry->title
    );

    ui_draw_text(
        16, 82, 0.35f,
        UI_MUTED,
        entry->summary
    );

    ui_draw_rounded_panel(
        12, 101, 296, 2, 1,
        UI_BORDER
    );

    ui_changelog_draw_wrapped(
        entry->details,
        detail_scroll,
        UI_CHANGELOG_VISIBLE_LINES,
        109.0f
    );

    ui_draw_rounded_panel(
        12, 216, 296, 2, 1,
        UI_BORDER
    );

    ui_draw_text(
        16, 225, 0.29f,
        UI_MUTED,
        "Left/Right: Version | Up/Down: Scroll | B: Back"
    );
}

/* =========================================================
   TEST PET
   ========================================================= */

static void ui_draw_test_pet(
    float x,
    float y,
    ES_PetState state
)
{
    static const char *sprite[8] =
    {
        "..OO....",
        ".OFFO...",
        "OFFWWFO.",
        "OFFEEFO.",
        ".OFFFO..",
        "..OFO...",
        ".O..O...",
        "OO..OO.."
    };

    const float pixel_size = 4.0f;

    u32 outline = C2D_Color32(48, 34, 32, 255);
    u32 orange = C2D_Color32(235, 133, 55, 255);
    u32 white = C2D_Color32(255, 235, 205, 255);
    u32 eyes = C2D_Color32(35, 38, 48, 255);

    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            char pixel = sprite[row][col];
            u32 color;

            switch (pixel)
            {
                case 'O':
                    color = outline;
                    break;

                case 'F':
                    color = orange;
                    break;

                case 'W':
                    color = white;
                    break;

                case 'E':
                    color = eyes;
                    break;

                default:
                    continue;
            }

            float offset_y = 0.0f;

            if (
                state == ES_PET_STATE_WALKING &&
                row == 7 &&
                ((int)(osGetTime() / 150) % 2 == 0)
            )
            {
                offset_y = -2.0f;
            }

            C2D_DrawRectSolid(
                x + (float)col * pixel_size,
                y + (float)row * pixel_size + offset_y,
                0.0f,
                pixel_size,
                pixel_size,
                color
            );
        }
    }
}

/* =========================================================
   PET PREVIEW
   ========================================================= */

static void ui_draw_pet_preview(ES_PetRuntime *runtime)
{
    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(16, 8, 0.58f, UI_ACCENT, "PET CREATOR");

    ui_draw_text(
        16, 34, 0.42f,
        UI_MUTED,
        runtime->active_pet->name
    );

    ui_draw_rounded_panel(
        12, 70, 296, 95, 8,
        UI_PANEL
    );

    ui_draw_text(
        24, 82, 0.50f,
        UI_TEXT,
        "PET PREVIEW"
    );

    const char *state_text = "Standing";

    switch (runtime->state)
    {
        case ES_PET_STATE_WALKING:
            state_text = "Walking";
            break;

        case ES_PET_STATE_IDLE:
            state_text = "Idle";
            break;

        case ES_PET_STATE_SLEEPING:
            state_text = "Sleeping";
            break;

        case ES_PET_STATE_REACTING:
            state_text = "Reacting!";
            break;

        default:
            state_text = "Standing";
            break;
    }

    ui_draw_text(
        24, 112, 0.52f,
        UI_ACCENT,
        state_text
    );

    ui_draw_text(
        24, 140, 0.40f,
        UI_MUTED,
        "Random movement"
    );

    ui_draw_rounded_panel(
        12, 178, 296, 2, 1,
        UI_BORDER
    );

    ui_draw_test_pet(
        runtime->position_x,
        190.0f,
        runtime->state
    );

    if (runtime->state == ES_PET_STATE_SLEEPING)
    {
        ui_draw_text(
            runtime->position_x + 24.0f,
            175, 0.45f,
            UI_ACCENT,
            "Z z z"
        );
    }

    ui_draw_text(
        12, 220, 0.38f,
        UI_TEXT,
        "Touch pet: Wake / React"
    );
}

/* =========================================================
   SUBMENU SELECTION
   ========================================================= */

static inline void ui_set_submenu_selection(int selected)
{
    if (selected < 0)
        selected = 0;

    if (selected >= ES_SUBMENU_ITEM_COUNT)
        selected = ES_SUBMENU_ITEM_COUNT - 1;

    ui_selected_submenu = selected;
}

/* =========================================================
   INITIALIZATION
   ========================================================= */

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

    ui_text_buffer = C2D_TextBufNew(8192);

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

/* =========================================================
   NORMAL RENDER
   ========================================================= */

static inline void ui_render(
    int selected,
    bool feature_open,
    int main_scroll
)
{
    if (!ui_initialized)
        return;

    if (!es_feature_is_valid(selected))
        selected = 0;

    C2D_TextBufClear(ui_text_buffer);

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(selected, feature_open);

    if (feature_open)
        ui_draw_feature(selected);
    else
        ui_draw_main_menu(selected, main_scroll);

    C3D_FrameEnd(0);
}

/* =========================================================
   CHANGELOG RENDER
   ========================================================= */

static inline void ui_render_changelog(
    int version_index,
    int detail_scroll
)
{
    if (!ui_initialized)
        return;

    int count = es_changelog_count();

    if (count <= 0)
        return;

    if (version_index < 0)
        version_index = 0;

    if (version_index >= count)
        version_index = count - 1;

    if (detail_scroll < 0)
        detail_scroll = 0;

    C2D_TextBufClear(ui_text_buffer);

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_changelog_top(version_index);
    ui_draw_changelog(version_index, detail_scroll);

    C3D_FrameEnd(0);
}

/* =========================================================
   PET PREVIEW RENDER
   ========================================================= */

static inline void ui_render_pet_preview(
    int selected,
    ES_PetRuntime *runtime
)
{
    if (!ui_initialized || runtime == NULL)
        return;

    if (!es_feature_is_valid(selected))
        selected = FEATURE_PET_CREATOR;

    C2D_TextBufClear(ui_text_buffer);

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(selected, true);
    ui_draw_pet_preview(runtime);

    C3D_FrameEnd(0);
}

/* =========================================================
   SHUTDOWN
   ========================================================= */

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
