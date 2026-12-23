
#ifndef THREE_DS_ES_UI_H
#define THREE_DS_ES_UI_H

#include <3ds.h>
#include <citro2d.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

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

#define UI_VERSION "v0.8.3"

#define UI_MAIN_VISIBLE_ITEMS 4
#define UI_MAIN_ROW_HEIGHT 38

#define UI_SUBMENU_CARD_Y 53
#define UI_SUBMENU_ROW_HEIGHT 36
#define UI_SUBMENU_CARD_HEIGHT 33

#define UI_CHANGELOG_VISIBLE_LINES 7
#define UI_CHANGELOG_LINE_LENGTH 42
#define UI_CHANGELOG_LINE_HEIGHT 16

#define UI_PET_PREVIEW_X 166.0f
#define UI_PET_PREVIEW_Y 94.0f
#define UI_PET_PREVIEW_WIDTH 130.0f
#define UI_PET_PREVIEW_HEIGHT 65.0f
#define UI_PET_PREVIEW_MAX_SOURCE_WIDTH 96
#define UI_PET_PREVIEW_MAX_SOURCE_HEIGHT 48
#define UI_PET_PREVIEW_MAX_PIXEL_SIZE 1.5f

#define UI_PET_SCREEN_WIDTH 320.0f
#define UI_PET_SCREEN_HEIGHT 240.0f

#define UI_NESTED_MENU_Y 53
#define UI_NESTED_MENU_ROW_HEIGHT 36
#define UI_NESTED_MENU_ROW_HEIGHT_CARD 33

#define UI_PET_ANIMATION_VISIBLE_ROWS 4

/* =========================================================
   GLOBAL UI STATE
   ========================================================= */

static C3D_RenderTarget *ui_top_target = NULL;
static C3D_RenderTarget *ui_bottom_target = NULL;
static C2D_TextBuf ui_text_buffer = NULL;

static bool ui_initialized = false;
static int ui_selected_submenu = 0;

static bool ui_submenu_enabled[FEATURE_COUNT][ES_SUBMENU_ITEM_COUNT] = {0};

static int ui_selected_walking_type = ES_PET_WALK_GROUND;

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

    if (scale <= 0.40f)
        scale *= 1.10f;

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
    if (!es_feature_is_valid(feature_id))
        return;

    if (
        feature_id == FEATURE_PETS ||
        feature_id == FEATURE_GAME_FORWARDERS
    )
        return;

    const ES_SubmenuItem *item =
        es_submenu_get(feature_id, item_id);

    if (item == NULL)
        return;

    if (
        item->status == NULL ||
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
        feature_id == FEATURE_PETS ||
        feature_id == FEATURE_GAME_FORWARDERS
    )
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
    int feature_id,
    int touch_x,
    int touch_y
)
{
    if (!es_feature_is_valid(feature_id))
        return -1;

    if (
        feature_id == FEATURE_PETS ||
        feature_id == FEATURE_GAME_FORWARDERS
    )
        return -1;

    int count = es_submenu_count(feature_id);

    for (int i = 0; i < count; i++)
    {
        const ES_SubmenuItem *item =
            es_submenu_get(feature_id, i);

        if (
            item == NULL ||
            item->status == NULL ||
            strcmp(item->status, "Planned") == 0
        )
            continue;

        int top =
            UI_SUBMENU_CARD_Y +
            i * UI_SUBMENU_ROW_HEIGHT;

        if (
            touch_x >= 263 &&
            touch_x <= 304 &&
            touch_y >= top + 6 &&
            touch_y <= top + 27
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

    ui_draw_panel(0, 70, 400, 8, C2D_Color32(17, 40, 67, 255));
    ui_draw_panel(0, 78, 400, 6, C2D_Color32(20, 50, 82, 255));
    ui_draw_panel(0, 84, 400, 5, C2D_Color32(23, 60, 98, 255));
    ui_draw_panel(0, 89, 400, 4, C2D_Color32(25, 69, 111, 255));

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

    ui_draw_rounded_panel(16, 12, 368, 54, 8, UI_PANEL);
    ui_draw_rounded_panel(16, 12, 6, 54, 3, UI_ACCENT);

    ui_draw_text(32, 19, 0.78f, UI_TEXT, "3DS-ES");
    ui_draw_text(32, 44, 0.43f, UI_MUTED, "ENHANCED SYSTEM");

    ui_draw_rounded_panel(322, 20, 52, 26, 6, UI_PANEL_ALT);
    ui_draw_text(328, 26, 0.43f, UI_ACCENT, UI_VERSION);

    ui_draw_rounded_panel(16, 101, 368, 112, 9, UI_PANEL);

    if (feature != NULL)
    {
        ui_draw_text(
            32, 114, 0.45f,
            UI_ACCENT,
            feature_open ? "FEATURE MENU" : "MAIN MENU"
        );

        ui_draw_text(32, 140, 0.72f, UI_TEXT, feature->name);
        ui_draw_text(32, 178, 0.46f, UI_MUTED, feature->description);
    }

    ui_draw_text(
        32, 220, 0.39f,
        UI_MUTED,
        "Nintendo 2DS | Developer Build"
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

    float y = 58.0f + (float)row * UI_MAIN_ROW_HEIGHT;
    bool is_selected = feature_id == selected;

    ui_draw_rounded_panel(
        12, y, 296, 34, 6,
        is_selected ? UI_PANEL_ALT : UI_PANEL
    );

    if (is_selected)
        ui_draw_rounded_panel(12, y + 5, 4, 24, 2, UI_ACCENT);

    ui_draw_text(
        23, y + 3, 0.44f,
        is_selected ? UI_ACCENT : UI_TEXT,
        feature->name
    );

    ui_draw_text(
        23, y + 19, 0.35f,
        ui_get_status_color(feature->status),
        ui_get_status_text(feature->status)
    );

    int progress = es_feature_get_progress(feature_id);

    ui_draw_progress_bar(174, y + 23, 92, 5, progress);

    char progress_text[8];

    snprintf(progress_text, sizeof(progress_text), "%d%%", progress);

    ui_draw_text(270, y + 17, 0.36f, UI_TEXT, progress_text);
}

static void ui_draw_main_menu(
    int selected,
    int scroll_offset
)
{
    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(16, 8, 0.62f, UI_TEXT, "MAIN MENU");
    ui_draw_text(16, 34, 0.44f, UI_MUTED, "Features and development progress");

    for (int row = 0; row < UI_MAIN_VISIBLE_ITEMS; row++)
    {
        int feature_id = scroll_offset + row;

        if (feature_id >= FEATURE_COUNT)
            break;

        ui_draw_feature_card(feature_id, row, selected);
    }

    /* Adjusted footer position */

    ui_draw_rounded_panel(12, 210, 296, 2, 1, UI_BORDER);
    ui_draw_text(16, 214, 0.36f, UI_MUTED, "A: Open | Y: To-Do");
    ui_draw_text(16, 225, 0.36f, UI_ACCENT, "SELECT: Changelog");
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
        ui_draw_rounded_panel(12, y + 5, 4, 23, 2, UI_ACCENT);

    ui_draw_text(
        25, y + 2, 0.42f,
        is_selected ? UI_ACCENT : UI_TEXT,
        item->name
    );

    ui_draw_text(
        25, y + 17, 0.33f,
        ui_get_status_color(item->status),
        ui_get_status_text(item->status)
    );

    int progress =
        es_submenu_get_progress(feature_id, item_id);

    ui_draw_progress_bar(132, y + 24, 75, 4, progress);

    char progress_text[8];

    snprintf(progress_text, sizeof(progress_text), "%d%%", progress);

    ui_draw_text(211, y + 18, 0.32f, UI_TEXT, progress_text);

    /*
     * Pets and Game Forwarders use navigation entries,
     * not feature switches.
     */

    if (
        feature_id != FEATURE_PETS &&
        feature_id != FEATURE_GAME_FORWARDERS
    )
    {
        bool available =
            item->status != NULL &&
            strcmp(item->status, "Planned") != 0;

        ui_draw_toggle(
            264, y + 7,
            ui_submenu_is_enabled(feature_id, item_id),
            available
        );
    }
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

    ui_draw_text(16, 7, 0.58f, UI_ACCENT, "FEATURE MENU");
    ui_draw_text(16, 30, 0.45f, UI_MUTED, feature->name);

    int count = es_submenu_count(selected);

    for (int i = 0; i < count; i++)
    {
        ui_draw_submenu_card(
            selected,
            i,
            ui_selected_submenu
        );
    }

    ui_draw_rounded_panel(12, 210, 296, 2, 1, UI_BORDER);

    ui_draw_text(
        16, 220, 0.39f,
        UI_MUTED,
        "Touch / A: Open or Switch | B: Back"
    );
}

/* =========================================================
   CHANGELOG
   ========================================================= */

static const ES_ChangelogEntry *ui_changelog_get(int index)
{
    int count = es_changelog_count();

    if (index < 0 || index >= count)
        return NULL;

    return es_changelog_get(count - 1 - index);
}

static void ui_draw_changelog_top(int version_index)
{
    const ES_ChangelogEntry *entry =
        ui_changelog_get(version_index);

    C2D_TargetClear(ui_top_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_top_target);

    ui_draw_top_layers();

    ui_draw_rounded_panel(16, 12, 368, 54, 8, UI_PANEL);
    ui_draw_rounded_panel(16, 12, 6, 54, 3, UI_ACCENT);

    ui_draw_text(32, 19, 0.78f, UI_TEXT, "3DS-ES");
    ui_draw_text(32, 44, 0.43f, UI_MUTED, "DEVELOPMENT HISTORY");

    ui_draw_rounded_panel(16, 101, 368, 112, 9, UI_PANEL);
    ui_draw_text(32, 114, 0.45f, UI_ACCENT, "CHANGELOG");

    if (entry != NULL)
    {
        ui_draw_text(32, 140, 0.80f, UI_TEXT, entry->version);
        ui_draw_text(32, 174, 0.45f, UI_MUTED, entry->title);
        ui_draw_text(32, 195, 0.42f, UI_MUTED, entry->date);
    }

    ui_draw_text(
        32, 220, 0.39f,
        UI_MUTED,
        "Nintendo 2DS | Development Archive"
    );
}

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
                    start_y + (float)drawn_lines * UI_CHANGELOG_LINE_HEIGHT,
                    0.40f,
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

static void ui_draw_changelog(
    int version_index,
    int detail_scroll
)
{
    const ES_ChangelogEntry *entry =
        ui_changelog_get(version_index);

    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(16, 7, 0.58f, UI_ACCENT, "CHANGELOG");

    if (entry == NULL)
    {
        ui_draw_text(16, 60, 0.45f, UI_TEXT, "No changelog entry available.");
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

    ui_draw_text(16, 29, 0.42f, UI_MUTED, version_label);

    ui_draw_rounded_panel(12, 50, 296, 25, 6, UI_PANEL);
    ui_draw_text(20, 56, 0.41f, UI_ACCENT, entry->title);

    ui_draw_text(16, 82, 0.39f, UI_MUTED, entry->summary);

    ui_draw_rounded_panel(12, 101, 296, 2, 1, UI_BORDER);

    ui_changelog_draw_wrapped(
        entry->details,
        detail_scroll,
        UI_CHANGELOG_VISIBLE_LINES,
        109.0f
    );

    ui_draw_rounded_panel(12, 216, 296, 2, 1, UI_BORDER);

    ui_draw_text(
        16, 225, 0.37f,
        UI_MUTED,
        "Left/Right: Version | Up/Down: Scroll | B: Back"
    );
}

/* =========================================================
   PET ANIMATION MENU MAPPING
   ========================================================= */

static inline ES_PetAnimationType
ui_pet_animation_type_from_menu_index(int menu_index)
{
    switch (menu_index)
    {
        case 0:
            return ES_PET_ANIM_SLEEP;

        case 1:
            return ES_PET_ANIM_WALK;

        case 2:
            return ES_PET_ANIM_STAND;

        case 3:
            return ES_PET_ANIM_IDLE;

        case 4:
            return ES_PET_ANIM_WAKEUP;

        case 5:
            return ES_PET_ANIM_CLICK;

        default:
            return ES_PET_ANIMATION_COUNT;
    }
}

/* =========================================================
   PET ANIMATION LOOKUP
   ========================================================= */

static const ES_PetAnimation *ui_pet_get_current_animation(
    const ES_PetRuntime *runtime
)
{
    const ES_Pet *pet;

    if (runtime == NULL || runtime->active_pet == NULL)
        return NULL;

    pet = runtime->active_pet;

    if (runtime->current_animation == ES_PET_ANIM_IDLE)
    {
        if (
            runtime->selected_idle_animation >=
                pet->idle_animation_count ||
            runtime->selected_idle_animation >=
                ES_PET_MAX_IDLE_ANIMATIONS
        )
            return NULL;

        return &pet->idle_animations[
            runtime->selected_idle_animation
        ];
    }

    if (
        (int)runtime->current_animation < 0 ||
        runtime->current_animation >= ES_PET_ANIMATION_COUNT
    )
        return NULL;

    return &pet->animations[
        runtime->current_animation
    ];
}

/* =========================================================
   PET FRAME DRAWING
   ========================================================= */

static bool ui_draw_pet_frame(
    const ES_PetRuntime *runtime
)
{
    const ES_Pet *pet;
    const ES_PetAnimation *animation;
    const ES_PetFrame *frame;

    unsigned int step_x;
    unsigned int step_y;
    unsigned int output_width;
    unsigned int output_height;

    float pixel_size;
    float draw_width;
    float draw_height;
    float draw_x;
    float draw_y;

    if (runtime == NULL || runtime->active_pet == NULL)
        return false;

    pet = runtime->active_pet;
    animation = ui_pet_get_current_animation(runtime);

    if (
        animation == NULL ||
        !animation->enabled ||
        animation->frames == NULL ||
        animation->frame_count == 0 ||
        runtime->current_frame >= animation->frame_count ||
        pet->width == 0 ||
        pet->height == 0
    )
        return false;

    frame = &animation->frames[runtime->current_frame];

    if (frame->pixels == NULL)
        return false;

    step_x =
        (pet->width + UI_PET_PREVIEW_MAX_SOURCE_WIDTH - 1) /
        UI_PET_PREVIEW_MAX_SOURCE_WIDTH;

    step_y =
        (pet->height + UI_PET_PREVIEW_MAX_SOURCE_HEIGHT - 1) /
        UI_PET_PREVIEW_MAX_SOURCE_HEIGHT;

    if (step_x < 1)
        step_x = 1;

    if (step_y < 1)
        step_y = 1;

    output_width = (pet->width + step_x - 1) / step_x;
    output_height = (pet->height + step_y - 1) / step_y;

    if (output_width == 0 || output_height == 0)
        return false;

    pixel_size = UI_PET_PREVIEW_MAX_PIXEL_SIZE;

    if (
        pixel_size * (float)output_width >
        UI_PET_PREVIEW_WIDTH
    )
        pixel_size = UI_PET_PREVIEW_WIDTH / (float)output_width;

    if (
        pixel_size * (float)output_height >
        UI_PET_PREVIEW_HEIGHT
    )
        pixel_size = UI_PET_PREVIEW_HEIGHT / (float)output_height;

    if (pixel_size <= 0.0f)
        return false;

    draw_width = (float)output_width * pixel_size;
    draw_height = (float)output_height * pixel_size;

    draw_x = UI_PET_PREVIEW_X +
        (UI_PET_PREVIEW_WIDTH - draw_width) / 2.0f;

    draw_y = UI_PET_PREVIEW_Y +
        (UI_PET_PREVIEW_HEIGHT - draw_height) / 2.0f;

    for (unsigned int out_y = 0; out_y < output_height; out_y++)
    {
        for (unsigned int out_x = 0; out_x < output_width; out_x++)
        {
            unsigned int transformed_x = out_x;
            unsigned int transformed_y = out_y;

            if (runtime->rotated_180)
            {
                transformed_x = output_width - 1 - transformed_x;
                transformed_y = output_height - 1 - transformed_y;
            }

            if (runtime->flipped_horizontal)
                transformed_x = output_width - 1 - transformed_x;

            if (runtime->flipped_vertical)
                transformed_y = output_height - 1 - transformed_y;

            unsigned int source_x = transformed_x * step_x;
            unsigned int source_y = transformed_y * step_y;

            if (source_x >= pet->width)
                source_x = pet->width - 1;

            if (source_y >= pet->height)
                source_y = pet->height - 1;

            size_t pixel_index =
                (size_t)source_y * pet->width + source_x;

            u32 color = frame->pixels[pixel_index];

            if (color == 0)
                continue;

            C2D_DrawRectSolid(
                draw_x + (float)out_x * pixel_size,
                draw_y + (float)out_y * pixel_size,
                0.0f,
                pixel_size,
                pixel_size,
                color
            );
        }
    }

    return true;
}

/* =========================================================
   PET ON MAIN MENU
   ========================================================= */

static bool ui_draw_pet_on_main_menu(
    const ES_PetRuntime *runtime
)
{
    const ES_Pet *pet;
    const ES_PetAnimation *animation;
    const ES_PetFrame *frame;

    if (runtime == NULL || runtime->active_pet == NULL)
        return false;

    pet = runtime->active_pet;
    animation = ui_pet_get_current_animation(runtime);

    if (
        animation == NULL ||
        !animation->enabled ||
        animation->frames == NULL ||
        animation->frame_count == 0 ||
        runtime->current_frame >= animation->frame_count ||
        pet->width == 0 ||
        pet->height == 0
    )
        return false;

    frame = &animation->frames[runtime->current_frame];

    if (frame->pixels == NULL)
        return false;

    for (unsigned int y = 0; y < pet->height; y++)
    {
        for (unsigned int x = 0; x < pet->width; x++)
        {
            unsigned int source_x = x;
            unsigned int source_y = y;

            if (runtime->rotated_180)
            {
                source_x = pet->width - 1 - source_x;
                source_y = pet->height - 1 - source_y;
            }

            if (runtime->flipped_horizontal)
                source_x = pet->width - 1 - source_x;

            if (runtime->flipped_vertical)
                source_y = pet->height - 1 - source_y;

            size_t pixel_index =
                (size_t)source_y * pet->width + source_x;

            u32 color = frame->pixels[pixel_index];

            if (color == 0)
                continue;

            float draw_x =
                runtime->position_x + (float)x;

            float draw_y =
                runtime->position_y + (float)y;

            if (
                draw_x < 0.0f ||
                draw_y < 0.0f ||
                draw_x >= UI_PET_SCREEN_WIDTH ||
                draw_y >= UI_PET_SCREEN_HEIGHT
            )
                continue;

            C2D_DrawRectSolid(
                draw_x,
                draw_y,
                0.1f,
                1.0f,
                1.0f,
                color
            );
        }
    }

    return true;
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
    ui_draw_text(16, 34, 0.45f, UI_MUTED, runtime->active_pet->name);

    ui_draw_rounded_panel(12, 70, 296, 95, 8, UI_PANEL);
    ui_draw_text(24, 82, 0.50f, UI_TEXT, "PET PREVIEW");

    const char *state_text = "Standing";

    switch (runtime->state)
    {
        case ES_PET_STATE_STANDING:
            state_text = "Standing";
            break;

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

        case ES_PET_STATE_WAKING_UP:
            state_text = "Waking up";
            break;

        default:
            state_text = "Unknown";
            break;
    }

    ui_draw_text(24, 112, 0.52f, UI_ACCENT, state_text);
    ui_draw_text(24, 140, 0.43f, UI_MUTED, "Animation preview");

    if (!ui_draw_pet_frame(runtime))
    {
        ui_draw_text(
            174, 120, 0.38f,
            UI_MUTED,
            "No frame available"
        );
    }

    ui_draw_rounded_panel(12, 178, 296, 2, 1, UI_BORDER);

    if (runtime->state == ES_PET_STATE_SLEEPING)
        ui_draw_text(24, 184, 0.45f, UI_ACCENT, "Z z z");

    ui_draw_text(12, 220, 0.40f, UI_TEXT, "Touch pet: Wake / React");
}

/* =========================================================
   PET MENU HELPERS
   ========================================================= */

static void ui_draw_pet_screen_header(
    const char *title,
    const char *subtitle
)
{
    C2D_TargetClear(ui_bottom_target, UI_BACKGROUND);
    C2D_SceneBegin(ui_bottom_target);

    ui_draw_text(16, 7, 0.58f, UI_ACCENT, title);

    if (subtitle != NULL)
        ui_draw_text(16, 30, 0.45f, UI_MUTED, subtitle);
}

static void ui_draw_pet_menu_item(
    int row,
    int selected,
    const char *name,
    const char *description
)
{
    float y =
        UI_NESTED_MENU_Y +
        (float)row * UI_NESTED_MENU_ROW_HEIGHT;

    bool active = row == selected;

    ui_draw_rounded_panel(
        12, y,
        296, UI_NESTED_MENU_ROW_HEIGHT_CARD,
        6,
        active ? UI_PANEL_ALT : UI_PANEL
    );

    if (active)
        ui_draw_rounded_panel(
            12, y + 5, 4, 23, 2, UI_ACCENT
        );

    ui_draw_text(
        25, y + 2, 0.42f,
        active ? UI_ACCENT : UI_TEXT,
        name
    );

    if (description != NULL)
        ui_draw_text(
            25, y + 17, 0.34f,
            UI_MUTED,
            description
        );
}

static void ui_draw_pet_footer(const char *message)
{
    ui_draw_rounded_panel(12, 210, 296, 2, 1, UI_BORDER);

    ui_draw_text(
        16, 220, 0.38f,
        UI_MUTED,
        message != NULL ? message : "A: Select | B: Back"
    );
}

static void ui_draw_pet_information(
    const char *title,
    const char *message,
    const char *detail
)
{
    ui_draw_pet_screen_header(title, NULL);

    ui_draw_rounded_panel(12, 57, 296, 112, 8, UI_PANEL);

    ui_draw_text(24, 72, 0.50f, UI_ACCENT, message);

    if (detail != NULL)
        ui_draw_text(24, 104, 0.40f, UI_MUTED, detail);

    ui_draw_pet_footer("B: Back");
}

/* =========================================================
   PET CREATOR MENU
   ========================================================= */

static void ui_draw_pet_creator(int selected)
{
    ui_draw_pet_screen_header(
        "PET CREATOR",
        "Create and configure your own pet"
    );

    for (int i = 0; i < es_pet_creator_section_count(); i++)
    {
        const char *name = es_pet_creator_section_get(i);

        const char *description = "";

        if (i == ES_PET_CREATOR_ANIMATIONS)
            description = "Create the pet's animations";
        else if (i == ES_PET_CREATOR_SETTINGS)
            description = "Configure pet behaviour";
        else if (i == ES_PET_CREATOR_SAVE)
            description = "Save your finished pet";

        ui_draw_pet_menu_item(
            i, selected,
            name != NULL ? name : "Unknown",
            description
        );
    }

    ui_draw_pet_footer("A: Open | B: Back");
}

/* =========================================================
   PET ANIMATIONS MENU
   ========================================================= */

static void ui_draw_pet_animations(int selected)
{
    ui_draw_pet_screen_header(
        "PET ANIMATIONS",
        "Choose an animation to edit"
    );

    int count = es_pet_creator_animation_count();

    if (count <= 0)
    {
        ui_draw_text(
            20, 75, 0.44f,
            UI_MUTED,
            "No animations available"
        );

        ui_draw_pet_footer("B: Back");
        return;
    }

    /* Keep selection inside the available animation range. */

    if (selected < 0)
        selected = 0;

    if (selected >= count)
        selected = count - 1;

    int first_visible = 0;

    if (selected >= UI_PET_ANIMATION_VISIBLE_ROWS)
    {
        first_visible =
            selected - UI_PET_ANIMATION_VISIBLE_ROWS + 1;
    }

    int last_visible =
        first_visible + UI_PET_ANIMATION_VISIBLE_ROWS;

    if (last_visible > count)
        last_visible = count;

    for (int i = first_visible; i < last_visible; i++)
    {
        const char *name = es_pet_creator_animation_get(i);

        const char *description = "";

        ES_PetAnimationType animation_type =
            ui_pet_animation_type_from_menu_index(i);

        if (animation_type == ES_PET_ANIM_IDLE)
            description = "Up to 5 different idle animations";
        else
            description = "Open sprite editor";

        int screen_row = i - first_visible;
        int visible_selected = selected - first_visible;

        ui_draw_pet_menu_item(
            screen_row,
            visible_selected,
            name != NULL ? name : "Unknown",
            description
        );
    }

    ui_draw_pet_footer("A: Edit animation | B: Back");
}

/* =========================================================
   PET SETTINGS MENU
   ========================================================= */

static void ui_draw_pet_settings(int selected)
{
    ui_draw_pet_screen_header(
        "PET SETTINGS",
        "Configure how your pet behaves"
    );

    for (int i = 0; i < es_pet_creator_settings_count(); i++)
    {
        const char *name = es_pet_creator_setting_get(i);

        const char *description = "";

        if (i == 0)
            description = "Set when the pet falls asleep";
        else if (i == 1)
            description = "Choose where the pet can walk";

        ui_draw_pet_menu_item(
            i, selected,
            name != NULL ? name : "Unknown",
            description
        );
    }

    ui_draw_pet_footer("A: Open setting | B: Back");
}

/* =========================================================
   PET WALKING TYPE SELECTION
   ========================================================= */

static inline void ui_set_pet_walking_type(int type)
{
    if (
        type < ES_PET_WALK_GROUND ||
        type >= ES_PET_WALKING_TYPE_COUNT
    )
        return;

    ui_selected_walking_type = type;
}

static inline int ui_get_pet_walking_type(void)
{
    return ui_selected_walking_type;
}

/* =========================================================
   PET WALKING TYPES
   ========================================================= */

static void ui_draw_pet_walking_types(int selected)
{
    ui_draw_pet_screen_header(
        "WALKING TYPE",
        "Choose where your pet moves"
    );

    for (int i = 0; i < es_pet_walking_type_count(); i++)
    {
        const char *name = es_pet_walking_type_get(i);

        const char *description = "";

        if (i == ES_PET_WALK_GROUND)
            description = "Moves along the bottom edge";
        else if (i == ES_PET_WALK_CEILING)
            description = "Walks upside down along the top edge";
        else if (i == ES_PET_WALK_HANGING)
            description = "Hangs upright down from the ceiling";

        ui_draw_pet_menu_item(
            i, selected,
            name != NULL ? name : "Unknown",
            description
        );

        float toggle_y =
            UI_NESTED_MENU_Y +
            (float)i * UI_NESTED_MENU_ROW_HEIGHT +
            7.0f;

        ui_draw_toggle(
            264,
            toggle_y,
            i == ui_selected_walking_type,
            true
        );
    }

    ui_draw_pet_footer("A: Select type | B: Back");
}

/* =========================================================
   PET LIBRARY
   ========================================================= */

static void ui_draw_pet_library(int selected)
{
    (void)selected;

    ui_draw_pet_information(
        "PET LIBRARY",
        "No saved pets yet",
        "Pet storage and pet selection are not implemented yet."
    );
}

/* =========================================================
   SAVE PET
   ========================================================= */

static void ui_draw_pet_save(void)
{
    ui_draw_pet_information(
        "SAVE PET",
        "Pet saving is not available yet",
        "Pet storage will be added in a later development step."
    );
}

/* =========================================================
   PET SPRITE EDITOR
   ========================================================= */

static void ui_draw_pet_sprite_editor(int selected_animation)
{
    const char *animation_name =
        es_pet_creator_animation_get(selected_animation);

    ui_draw_pet_screen_header(
        "SPRITE EDITOR",
        animation_name != NULL ? animation_name : "Pet animation"
    );

    ui_draw_rounded_panel(12, 55, 296, 112, 8, UI_PANEL);

    ui_draw_text(
        24, 69, 0.46f,
        UI_ACCENT,
        "ANIMATION CANVAS"
    );

    ui_draw_rounded_panel(
        85, 91, 150, 58, 4,
        C2D_Color32(16, 29, 45, 255)
    );

    ui_draw_text(
        105, 110, 0.40f,
        UI_MUTED,
        "Editor coming next"
    );

    /* Repositioned editing tool labels. */

    ui_draw_text(
        16, 170, 0.36f,
        UI_TEXT,
        "Planned editing tools:"
    );

    ui_draw_text(
        20, 184, 0.34f,
        UI_MUTED,
        "Rotate 90 / 180 degrees"
    );

    ui_draw_text(
        20, 196, 0.34f,
        UI_MUTED,
        "Flip horizontal / vertical"
    );

    ui_draw_pet_footer("B: Back");
}

/* =========================================================
   PET SLEEP SETTINGS
   ========================================================= */

static void ui_draw_pet_sleep_settings(void)
{
    ui_draw_pet_screen_header(
        "SLEEP SETTINGS",
        NULL
    );

    ui_draw_rounded_panel(
        12, 57, 296, 112, 8,
        UI_PANEL
    );

    ui_draw_text(
        24, 72, 0.50f,
        UI_ACCENT,
        "Sleep timer configuration"
    );

    /* Split the explanation into shorter lines. */

    ui_draw_text(
        24, 104, 0.40f,
        UI_MUTED,
        "The time before your pet"
    );

    ui_draw_text(
        24, 120, 0.40f,
        UI_MUTED,
        "falls asleep can be configured"
    );

    ui_draw_text(
        24, 136, 0.40f,
        UI_MUTED,
        "here later."
    );

    ui_draw_pet_footer("B: Back");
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

    ui_top_target = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);
    ui_bottom_target = C2D_CreateScreenTarget(GFX_BOTTOM, GFX_LEFT);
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
   NORMAL RENDER WITH PET
   ========================================================= */

static inline void ui_render_with_pet(
    int selected,
    bool feature_open,
    int main_scroll,
    ES_PetRuntime *runtime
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
    {
        ui_draw_feature(selected);
    }
    else
    {
        ui_draw_main_menu(selected, main_scroll);

        if (runtime != NULL)
            ui_draw_pet_on_main_menu(runtime);
    }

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
        selected = FEATURE_PETS;

    C2D_TextBufClear(ui_text_buffer);

    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(selected, true);
    ui_draw_pet_preview(runtime);

    C3D_FrameEnd(0);
}

/* =========================================================
   PET SCREEN RENDER FUNCTIONS
   ========================================================= */

static inline void ui_render_pet_creator(int selected)
{
    if (!ui_initialized)
        return;

    C2D_TextBufClear(ui_text_buffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(FEATURE_PETS, true);
    ui_draw_pet_creator(selected);

    C3D_FrameEnd(0);
}

static inline void ui_render_pet_animations(int selected)
{
    if (!ui_initialized)
        return;

    C2D_TextBufClear(ui_text_buffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(FEATURE_PETS, true);
    ui_draw_pet_animations(selected);

    C3D_FrameEnd(0);
}

static inline void ui_render_pet_settings(int selected)
{
    if (!ui_initialized)
        return;

    C2D_TextBufClear(ui_text_buffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(FEATURE_PETS, true);
    ui_draw_pet_settings(selected);

    C3D_FrameEnd(0);
}

static inline void ui_render_pet_walking_types(int selected)
{
    if (!ui_initialized)
        return;

    C2D_TextBufClear(ui_text_buffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(FEATURE_PETS, true);
    ui_draw_pet_walking_types(selected);

    C3D_FrameEnd(0);
}

static inline void ui_render_pet_library(int selected)
{
    if (!ui_initialized)
        return;

    C2D_TextBufClear(ui_text_buffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(FEATURE_PETS, true);
    ui_draw_pet_library(selected);

    C3D_FrameEnd(0);
}

static inline void ui_render_pet_save(void)
{
    if (!ui_initialized)
        return;

    C2D_TextBufClear(ui_text_buffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(FEATURE_PETS, true);
    ui_draw_pet_save();

    C3D_FrameEnd(0);
}

static inline void ui_render_pet_sprite_editor(int selected_animation)
{
    if (!ui_initialized)
        return;

    C2D_TextBufClear(ui_text_buffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(FEATURE_PETS, true);
    ui_draw_pet_sprite_editor(selected_animation);

    C3D_FrameEnd(0);
}

static inline void ui_render_pet_sleep_settings(void)
{
    if (!ui_initialized)
        return;

    C2D_TextBufClear(ui_text_buffer);
    C3D_FrameBegin(C3D_FRAME_SYNCDRAW);

    ui_draw_top(FEATURE_PETS, true);
    ui_draw_pet_sleep_settings();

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
