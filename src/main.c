
/*
 * 3DS Enhanced System (3DS-ES)
 * Main Application
 *
 * Target: Original Nintendo 2DS
 * Version: 0.4.0
 */

#include <3ds.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "ui.h"
#include "pet.h"
#include "todo.h"
#include "changelog.h"

#define MAIN_VISIBLE_ITEMS 4
#define MAIN_ITEM_Y 58
#define MAIN_ITEM_HEIGHT 38

#define SUBMENU_ITEM_Y 53
#define SUBMENU_ITEM_HEIGHT 51

#define CHANGELOG_LINE_LENGTH 46
#define CHANGELOG_VISIBLE_LINES 7

typedef enum
{
    SCREEN_MAIN_MENU = 0,
    SCREEN_FEATURE,
    SCREEN_PET_PREVIEW,
    SCREEN_TODO,
    SCREEN_CHANGELOG
} AppScreen;

static AppScreen current_screen = SCREEN_MAIN_MENU;

static int selected_item = 0;
static int selected_submenu = 0;
static int main_scroll = 0;

static int todo_selected = 0;
static int todo_scroll = 0;

/* Changelog navigation */
static int changelog_version = 0;
static int changelog_scroll = 0;

static bool ui_dirty = true;

static bool touch_active = false;
static bool touch_moved = false;

static int touch_start_x = 0;
static int touch_start_y = 0;
static int touch_last_y = 0;

/* =========================================================
   TEST PET
   ========================================================= */

static ES_Pet test_pet =
{
    .name = "Test Pet",
    .width = 32,
    .height = 32,

    .behavior = ES_PET_BEHAVIOR_RANDOM,

    .movement =
    {
        .min_walk_seconds = 2,
        .max_walk_seconds = 5,
        .min_stand_seconds = 2,
        .max_stand_seconds = 4,
        .random_idle_enabled = false
    },

    .walk_speed = 65.0f,
    .sleep_after_seconds = 120,

    .can_walk = true,
    .can_idle = false,
    .can_sleep = true,
    .can_react_to_touch = true
};

static ES_PetRuntime pet_runtime;

/* =========================================================
   MAIN MENU SCROLLING
   ========================================================= */

static int get_max_main_scroll(void)
{
    int result = FEATURE_COUNT - MAIN_VISIBLE_ITEMS;

    return result > 0 ? result : 0;
}

static void keep_selection_visible(void)
{
    if (selected_item < main_scroll)
        main_scroll = selected_item;

    if (selected_item >= main_scroll + MAIN_VISIBLE_ITEMS)
        main_scroll = selected_item - MAIN_VISIBLE_ITEMS + 1;

    if (main_scroll < 0)
        main_scroll = 0;

    if (main_scroll > get_max_main_scroll())
        main_scroll = get_max_main_scroll();
}

static void move_main_selection(int direction)
{
    selected_item += direction;

    if (selected_item < 0)
        selected_item = FEATURE_COUNT - 1;

    if (selected_item >= FEATURE_COUNT)
        selected_item = 0;

    keep_selection_visible();

    ui_dirty = true;
}

/* =========================================================
   SUBMENU NAVIGATION
   ========================================================= */

static void move_submenu_selection(int direction)
{
    int count = es_submenu_count(selected_item);

    if (count <= 0)
        return;

    selected_submenu += direction;

    if (selected_submenu < 0)
        selected_submenu = count - 1;

    if (selected_submenu >= count)
        selected_submenu = 0;

    ui_dirty = true;
}

/* =========================================================
   TODO NAVIGATION
   ========================================================= */

static void keep_todo_selection_visible(void)
{
    if (todo_selected < todo_scroll)
        todo_scroll = todo_selected;

    if (todo_selected >= todo_scroll + TODO_VISIBLE_ROWS)
        todo_scroll =
            todo_selected - TODO_VISIBLE_ROWS + 1;

    int max_scroll = TODO_ROW_COUNT - TODO_VISIBLE_ROWS;

    if (max_scroll < 0)
        max_scroll = 0;

    if (todo_scroll < 0)
        todo_scroll = 0;

    if (todo_scroll > max_scroll)
        todo_scroll = max_scroll;
}

static void move_todo_selection(int direction)
{
    todo_selected += direction;

    if (todo_selected < 0)
        todo_selected = TODO_ROW_COUNT - 1;

    if (todo_selected >= TODO_ROW_COUNT)
        todo_selected = 0;

    keep_todo_selection_visible();

    ui_dirty = true;
}

/* =========================================================
   CHANGELOG NAVIGATION
   ========================================================= */

/*
 * Counts the number of display lines after wrapping
 * the changelog text to the UI line length.
 */

static int changelog_count_display_lines(const char *text)
{
    if (text == NULL)
        return 0;

    int total_lines = 0;
    int current_length = 0;

    for (int i = 0; ; i++)
    {
        char character = text[i];

        if (character == '\0' || character == '\n')
        {
            if (current_length == 0)
            {
                total_lines++;
            }
            else
            {
                total_lines +=
                    (current_length + CHANGELOG_LINE_LENGTH - 1) /
                    CHANGELOG_LINE_LENGTH;
            }

            current_length = 0;

            if (character == '\0')
                break;
        }
        else
        {
            current_length++;
        }
    }

    return total_lines;
}

static int get_changelog_max_scroll(void)
{
    const ES_ChangelogEntry *entry =
        es_changelog_get(
            es_changelog_count() - 1 - changelog_version
        );

    if (entry == NULL)
        return 0;

    int total_lines =
        changelog_count_display_lines(entry->details);

    int max_scroll =
        total_lines - CHANGELOG_VISIBLE_LINES;

    return max_scroll > 0 ? max_scroll : 0;
}

static void keep_changelog_scroll_valid(void)
{
    if (changelog_scroll < 0)
        changelog_scroll = 0;

    int max_scroll = get_changelog_max_scroll();

    if (changelog_scroll > max_scroll)
        changelog_scroll = max_scroll;
}

static void open_changelog_screen(void)
{
    /*
     * Version index 0 represents the newest entry.
     */

    changelog_version = 0;
    changelog_scroll = 0;

    current_screen = SCREEN_CHANGELOG;

    ui_dirty = true;
}

static void return_from_changelog(void)
{
    current_screen = SCREEN_MAIN_MENU;

    ui_dirty = true;
}

static void move_changelog_version(int direction)
{
    int count = es_changelog_count();

    if (count <= 0)
        return;

    changelog_version += direction;

    if (changelog_version < 0)
        changelog_version = count - 1;

    if (changelog_version >= count)
        changelog_version = 0;

    changelog_scroll = 0;

    ui_dirty = true;
}

static void move_changelog_scroll(int direction)
{
    changelog_scroll += direction;

    keep_changelog_scroll_valid();

    ui_dirty = true;
}

/* =========================================================
   SUBMENU SWITCHES
   ========================================================= */

static void toggle_selected_submenu(void)
{
    if (!es_feature_is_valid(selected_item))
        return;

    int count = es_submenu_count(selected_item);

    if (
        selected_submenu < 0 ||
        selected_submenu >= count
    )
        return;

    ui_submenu_toggle(
        selected_item,
        selected_submenu
    );

    ui_dirty = true;
}

/* =========================================================
   SCREEN NAVIGATION
   ========================================================= */

static void open_selected_feature(void)
{
    if (es_feature_get(selected_item) == NULL)
        return;

    selected_submenu = 0;

    current_screen = SCREEN_FEATURE;

    ui_dirty = true;
}

static void return_to_main_menu(void)
{
    current_screen = SCREEN_MAIN_MENU;

    selected_submenu = 0;

    ui_dirty = true;
}

static void open_todo_screen(void)
{
    todo_selected = 0;
    todo_scroll = 0;

    current_screen = SCREEN_TODO;

    ui_dirty = true;
}

static void return_from_todo(void)
{
    current_screen = SCREEN_MAIN_MENU;

    ui_dirty = true;
}

static void open_pet_preview(void)
{
    ES_PetRuntime_Init(
        &pet_runtime,
        &test_pet
    );

    current_screen = SCREEN_PET_PREVIEW;

    ui_dirty = true;
}

static void open_selected_submenu(void)
{
    if (
        selected_item == FEATURE_PET_CREATOR &&
        selected_submenu == 0
    )
    {
        open_pet_preview();
    }
}

/* =========================================================
   MAIN MENU BUTTON INPUT
   ========================================================= */

static void handle_main_menu_input(u32 keys)
{
    if (keys & KEY_UP)
        move_main_selection(-1);

    if (keys & KEY_DOWN)
        move_main_selection(1);

    if (keys & KEY_LEFT)
    {
        if (main_scroll > 0)
        {
            main_scroll--;
            ui_dirty = true;
        }
    }

    if (keys & KEY_RIGHT)
    {
        if (main_scroll < get_max_main_scroll())
        {
            main_scroll++;
            ui_dirty = true;
        }
    }

    if (keys & KEY_Y)
        open_todo_screen();

    if (keys & KEY_SELECT)
        open_changelog_screen();

    if (keys & KEY_A)
        open_selected_feature();
}

/* =========================================================
   FEATURE MENU BUTTON INPUT
   ========================================================= */

static void handle_feature_input(u32 keys)
{
    if (keys & KEY_UP)
        move_submenu_selection(-1);

    if (keys & KEY_DOWN)
        move_submenu_selection(1);

    if (keys & KEY_X)
        toggle_selected_submenu();

    if (keys & KEY_A)
        open_selected_submenu();

    if (keys & KEY_B)
        return_to_main_menu();
}

/* =========================================================
   TODO SCREEN BUTTON INPUT
   ========================================================= */

static void handle_todo_input(u32 keys)
{
    if (keys & KEY_UP)
        move_todo_selection(-1);

    if (keys & KEY_DOWN)
        move_todo_selection(1);

    if (keys & KEY_LEFT)
    {
        todo_selected -= TODO_VISIBLE_ROWS;

        if (todo_selected < 0)
            todo_selected = 0;

        keep_todo_selection_visible();
        ui_dirty = true;
    }

    if (keys & KEY_RIGHT)
    {
        todo_selected += TODO_VISIBLE_ROWS;

        if (todo_selected >= TODO_ROW_COUNT)
            todo_selected = TODO_ROW_COUNT - 1;

        keep_todo_selection_visible();
        ui_dirty = true;
    }

    if (keys & KEY_B)
        return_from_todo();
}

/* =========================================================
   CHANGELOG BUTTON INPUT
   ========================================================= */

static void handle_changelog_input(u32 keys)
{
    if (keys & KEY_LEFT)
        move_changelog_version(1);

    if (keys & KEY_RIGHT)
        move_changelog_version(-1);

    if (keys & KEY_UP)
        move_changelog_scroll(-1);

    if (keys & KEY_DOWN)
        move_changelog_scroll(1);

    if (keys & KEY_B)
        return_from_changelog();
}

/* =========================================================
   PET PREVIEW BUTTON INPUT
   ========================================================= */

static void handle_pet_preview_input(u32 keys)
{
    if (keys & KEY_B)
    {
        current_screen = SCREEN_FEATURE;

        ui_dirty = true;

        return;
    }

    if (keys & KEY_TOUCH)
    {
        touchPosition touch;

        hidTouchRead(&touch);

        float pet_x = pet_runtime.position_x;
        float pet_y = 190.0f;

        if (
            touch.px >= pet_x &&
            touch.px <= pet_x + 32.0f &&
            touch.py >= pet_y &&
            touch.py <= pet_y + 32.0f
        )
        {
            ES_PetRuntime_Touch(&pet_runtime);
        }
    }
}

/* =========================================================
   TOUCH INPUT
   ========================================================= */

static void handle_menu_touch(
    u32 down,
    u32 held,
    u32 up
)
{
    if (down & KEY_TOUCH)
    {
        touchPosition touch;

        hidTouchRead(&touch);

        touch_active = true;
        touch_moved = false;

        touch_start_x = touch.px;
        touch_start_y = touch.py;
        touch_last_y = touch.py;
    }

    if (touch_active && (held & KEY_TOUCH))
    {
        touchPosition touch;

        hidTouchRead(&touch);

        int difference =
            touch.py - touch_start_y;

        if (difference > 18 || difference < -18)
            touch_moved = true;

        if (
            touch_moved &&
            current_screen == SCREEN_MAIN_MENU
        )
        {
            int movement =
                touch.py - touch_last_y;

            if (movement <= -18)
            {
                if (main_scroll < get_max_main_scroll())
                {
                    main_scroll++;
                    ui_dirty = true;
                }

                touch_last_y = touch.py;
            }
            else if (movement >= 18)
            {
                if (main_scroll > 0)
                {
                    main_scroll--;
                    ui_dirty = true;
                }

                touch_last_y = touch.py;
            }
        }

        if (
            touch_moved &&
            current_screen == SCREEN_TODO
        )
        {
            int movement =
                touch.py - touch_last_y;

            if (movement <= -18)
            {
                move_todo_selection(1);
                touch_last_y = touch.py;
            }
            else if (movement >= 18)
            {
                move_todo_selection(-1);
                touch_last_y = touch.py;
            }
        }

        if (
            touch_moved &&
            current_screen == SCREEN_CHANGELOG
        )
        {
            int movement =
                touch.py - touch_last_y;

            if (movement <= -18)
            {
                move_changelog_scroll(1);
                touch_last_y = touch.py;
            }
            else if (movement >= 18)
            {
                move_changelog_scroll(-1);
                touch_last_y = touch.py;
            }
        }
    }

    if (touch_active && (up & KEY_TOUCH))
    {
        if (!touch_moved)
        {
            int x = touch_start_x;
            int y = touch_start_y;

            if (x >= 10 && x <= 310)
            {
                if (current_screen == SCREEN_MAIN_MENU)
                {
                    /*
                     * The bottom area opens DEV TO-DO.
                     */

                    if (y >= 216)
                    {
                        open_todo_screen();
                    }
                    else if (y >= MAIN_ITEM_Y)
                    {
                        int row =
                            (y - MAIN_ITEM_Y) /
                            MAIN_ITEM_HEIGHT;

                        if (
                            row >= 0 &&
                            row < MAIN_VISIBLE_ITEMS
                        )
                        {
                            int item =
                                main_scroll + row;

                            if (item < FEATURE_COUNT)
                            {
                                selected_item = item;

                                keep_selection_visible();

                                open_selected_feature();
                            }
                        }
                    }
                }
                else if (current_screen == SCREEN_FEATURE)
                {
                    if (y >= SUBMENU_ITEM_Y)
                    {
                        int row =
                            (y - SUBMENU_ITEM_Y) /
                            SUBMENU_ITEM_HEIGHT;

                        int count =
                            es_submenu_count(selected_item);

                        if (
                            row >= 0 &&
                            row < count
                        )
                        {
                            selected_submenu = row;

                            ui_set_submenu_selection(
                                selected_submenu
                            );

                            int switch_item =
                                ui_submenu_toggle_get_hit(
                                    x,
                                    y
                                );

                            if (switch_item >= 0)
                            {
                                selected_submenu =
                                    switch_item;

                                ui_set_submenu_selection(
                                    selected_submenu
                                );

                                toggle_selected_submenu();
                            }
                            else
                            {
                                ui_dirty = true;
                                open_selected_submenu();
                            }
                        }
                    }
                }
                else if (current_screen == SCREEN_TODO)
                {
                    if (y >= TODO_FIRST_ROW_Y)
                    {
                        int row =
                            (y - TODO_FIRST_ROW_Y) /
                            TODO_ROW_HEIGHT;

                        if (
                            row >= 0 &&
                            row < TODO_VISIBLE_ROWS
                        )
                        {
                            todo_selected =
                                todo_scroll + row;

                            if (todo_selected < TODO_ROW_COUNT)
                            {
                                keep_todo_selection_visible();
                                ui_dirty = true;
                            }
                        }
                    }
                }
            }
        }

        touch_active = false;
        touch_moved = false;
    }
}

/* =========================================================
   MAIN
   ========================================================= */

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    gfxInitDefault();

    gfxSet3D(false);

    srand((unsigned int)osGetTime());

    if (!ui_init())
    {
        gfxExit();
        return 1;
    }

    ES_PetRuntime_Init(
        &pet_runtime,
        &test_pet
    );

    u64 previous_time = osGetTime();

    while (aptMainLoop())
    {
        hidScanInput();

        u32 keys_down = hidKeysDown();
        u32 keys_held = hidKeysHeld();
        u32 keys_up = hidKeysUp();

        if (keys_down & KEY_START)
            break;

        switch (current_screen)
        {
            case SCREEN_MAIN_MENU:
                handle_main_menu_input(keys_down);
                break;

            case SCREEN_FEATURE:
                handle_feature_input(keys_down);
                break;

            case SCREEN_PET_PREVIEW:
                handle_pet_preview_input(keys_down);
                break;

            case SCREEN_TODO:
                handle_todo_input(keys_down);
                break;

            case SCREEN_CHANGELOG:
                handle_changelog_input(keys_down);
                break;

            default:
                return_to_main_menu();
                break;
        }

        if (current_screen != SCREEN_PET_PREVIEW)
        {
            handle_menu_touch(
                keys_down,
                keys_held,
                keys_up
            );
        }

        ui_set_submenu_selection(
            selected_submenu
        );

        if (current_screen == SCREEN_PET_PREVIEW)
        {
            u64 current_time = osGetTime();

            float delta_seconds =
                (float)(current_time - previous_time) /
                1000.0f;

            if (delta_seconds > 0.1f)
                delta_seconds = 0.1f;

            previous_time = current_time;

            ES_PetRuntime_Update(
                &pet_runtime,
                delta_seconds,
                288.0f
            );

            ui_render_pet_preview(
                selected_item,
                &pet_runtime
            );
        }
        else if (current_screen == SCREEN_TODO)
        {
            if (ui_dirty)
            {
                ui_render_todo(
                    todo_selected,
                    todo_scroll
                );

                ui_dirty = false;
            }
        }
        else if (current_screen == SCREEN_CHANGELOG)
        {
            if (ui_dirty)
            {
                ui_render_changelog(
                    changelog_version,
                    changelog_scroll
                );

                ui_dirty = false;
            }
        }
        else if (ui_dirty)
        {
            ui_render(
                selected_item,
                current_screen == SCREEN_FEATURE,
                main_scroll
            );

            ui_dirty = false;
        }

        gspWaitForVBlank();
    }

    ui_exit();

    gfxExit();

    return 0;
}
