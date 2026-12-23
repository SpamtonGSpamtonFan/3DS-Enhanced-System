
/*
 * 3DS Enhanced System (3DS-ES)
 * Main Application
 *
 * Target: Original Nintendo 2DS
 * Version: 0.8.3
 */

#include <3ds.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "ui.h"
#include "todo.h"
#include "changelog.h"
#include "features.h"
#include "pet.h"
#include "pet_sprite.h"

/* =========================================================
   GENERAL SETTINGS
   ========================================================= */
#define MAIN_VISIBLE_ITEMS 4
#define MAIN_ITEM_Y 58
#define MAIN_ITEM_HEIGHT 38

#define SUBMENU_ITEM_Y 53
#define SUBMENU_ITEM_HEIGHT 36

#define CHANGELOG_LINE_LENGTH 46
#define CHANGELOG_VISIBLE_LINES 7

#define NESTED_MENU_FIRST_Y 53
#define NESTED_MENU_ITEM_HEIGHT 36

#define PET_SCREEN_WIDTH 320
#define PET_DEFAULT_WIDTH 32
#define PET_DEFAULT_HEIGHT 32
#define PET_UPDATE_DELTA (1.0f / 60.0f)

/* =========================================================
   APP SCREENS
   ========================================================= */

typedef enum
{
    SCREEN_MAIN_MENU = 0,
    SCREEN_FEATURE,
    SCREEN_TODO,
    SCREEN_CHANGELOG,
    SCREEN_PET_CREATOR,
    SCREEN_PET_ANIMATIONS,
    SCREEN_PET_SETTINGS,
    SCREEN_PET_WALKING_TYPES,
    SCREEN_PET_SLEEP_SETTINGS,
    SCREEN_PET_SPRITE_EDITOR,
    SCREEN_PET_LIBRARY,
    SCREEN_PET_SAVE,
    SCREEN_PET_PREVIEW

} AppScreen;

/* =========================================================
   GLOBAL STATE
   ========================================================= */

static AppScreen current_screen = SCREEN_MAIN_MENU;
static int selected_item = 0;
static int selected_submenu = 0;
static int main_scroll = 0;

static int nested_selected = 0;

static int todo_selected = 0;
static int todo_scroll = 0;

static int changelog_version = 0;
static int changelog_scroll = 0;

static int selected_pet_animation = 0;

static bool ui_dirty = true;

/* =========================================================
   PET SYSTEM
   ========================================================= */
static ES_Pet active_pet;
static ES_PetRuntime pet_runtime;

static bool pet_initialized = false;

/* =========================================================
   TOUCH STATE
   ========================================================= */

static bool touch_active = false;
static bool touch_moved = false;

static int touch_start_x = 0;
static int touch_start_y = 0;
static int touch_last_y = 0;

/* =========================================================
   PET INITIALIZATION AND UPDATE
   ========================================================= */

static bool initialize_pet_system(void)
{
    if (!ES_Pet_Init(
        &active_pet,
        "My Pet",
        PET_DEFAULT_WIDTH,
        PET_DEFAULT_HEIGHT
    ))
    {
        return false;
    }

    /*
     * Create the default turquoise plus mascot
     * and load all of its animation frames.
     */
    if (!ES_PetSprite_Create(&active_pet))
    {
        ES_Pet_Free(&active_pet);
        return false;
    }

    /*
     * Initialize the runtime only after
     * the animation frames are available.
     */

    ES_PetRuntime_Init(
        &pet_runtime,
        &active_pet
    );

    ui_set_pet_walking_type(
        active_pet.walking_type
    );

    pet_initialized = true;

    return true;
}

static void update_pet_system(void)
{
    if (!pet_initialized)
        return;

    ES_PetRuntime_Update(
        &pet_runtime,
        PET_UPDATE_DELTA,
        (float)PET_SCREEN_WIDTH
    );

    /*
     * The Pet Runtime handles:
     * - Ground positioning
     * - Ceiling positioning
     * - Hanging positioning
     * - Walking direction
     * - Sprite rotation
     */

    /*
     * Redraw continuously while the pet is visible.
     * This allows movement and animation frames
     * to appear on the screen.
     */
    if (
        current_screen == SCREEN_MAIN_MENU ||
        current_screen == SCREEN_PET_PREVIEW
    )
    {
        ui_dirty = true;
    }
}

static void cleanup_pet_system(void)
{
    if (!pet_initialized)
        return;

    ES_Pet_Free(&active_pet);

    pet_initialized = false;
}

/* =========================================================
   PET TOUCH DETECTION
   ========================================================= */
static bool pet_contains_touch(int x, int y)
{
    float left;
    float top;
    float right;
    float bottom;

    if (!pet_initialized)
        return false;

    left = pet_runtime.position_x;
    top = pet_runtime.position_y;

    right = left + (float)active_pet.width;
    bottom = top + (float)active_pet.height;

    return
        (float)x >= left &&
        (float)x < right &&
        (float)y >= top &&
        (float)y < bottom;
}

/* =========================================================
   MAIN MENU SCROLLING
   ========================================================= */

static int get_max_main_scroll(void)
{
    int result =
        FEATURE_COUNT - MAIN_VISIBLE_ITEMS;

    return result > 0 ? result : 0;
}

static void keep_selection_visible(void)
{
    if (selected_item < main_scroll)
        main_scroll = selected_item;

    if (
        selected_item >=
        main_scroll + MAIN_VISIBLE_ITEMS
    )
    {
        main_scroll =
            selected_item - MAIN_VISIBLE_ITEMS + 1;
    }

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
   FEATURE MENU NAVIGATION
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
   NESTED MENU NAVIGATION
   ========================================================= */

static int get_nested_menu_count(void)
{
    switch (current_screen)
    {
        case SCREEN_PET_CREATOR:
            return es_pet_creator_section_count();

        case SCREEN_PET_ANIMATIONS:
            return es_pet_creator_animation_count();

        case SCREEN_PET_SETTINGS:
            return es_pet_creator_settings_count();

        case SCREEN_PET_WALKING_TYPES:
            return es_pet_walking_type_count();

        default:
            return 0;
    }
}

static void move_nested_selection(int direction)
{
    int count = get_nested_menu_count();

    if (count <= 0)
        return;

    nested_selected += direction;

    if (nested_selected < 0)
        nested_selected = count - 1;

    if (nested_selected >= count)
        nested_selected = 0;

    ui_dirty = true;
}

/* =========================================================
   TODO NAVIGATION
   ========================================================= */

static void keep_todo_selection_visible(void)
{
    if (todo_selected < todo_scroll)
        todo_scroll = todo_selected;

    if (
        todo_selected >=
        todo_scroll + TODO_VISIBLE_ROWS
    )
    {
        todo_scroll =
            todo_selected - TODO_VISIBLE_ROWS + 1;
    }

    int max_scroll =
        TODO_ROW_COUNT - TODO_VISIBLE_ROWS;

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

static int changelog_count_display_lines(
    const char *text
)
{
    if (text == NULL)
        return 0;

    int total_lines = 0;
    int current_length = 0;

    for (int i = 0; ; i++)
    {
        char character = text[i];

        if (
            character == '\0' ||
            character == '\n'
        )
        {
            if (current_length == 0)
            {
                total_lines++;
            }
            else
            {
                total_lines +=
                    (current_length +
                     CHANGELOG_LINE_LENGTH - 1) /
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
    int count = es_changelog_count();

    if (count <= 0)
        return 0;

    const ES_ChangelogEntry *entry =
        es_changelog_get(
            count - 1 - changelog_version
        );

    if (entry == NULL)
        return 0;

    int total_lines =
        changelog_count_display_lines(
            entry->details
        );

    int max_scroll =
        total_lines - CHANGELOG_VISIBLE_LINES;

    return max_scroll > 0 ? max_scroll : 0;
}

static void keep_changelog_scroll_valid(void)
{
    if (changelog_scroll < 0)
        changelog_scroll = 0;

    int max_scroll =
        get_changelog_max_scroll();

    if (changelog_scroll > max_scroll)
        changelog_scroll = max_scroll;
}

static void open_changelog_screen(void)
{
    changelog_version = 0;
    changelog_scroll = 0;

    current_screen = SCREEN_CHANGELOG;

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
   SCREEN NAVIGATION
   ========================================================= */

static void return_to_main_menu(void)
{
    current_screen = SCREEN_MAIN_MENU;
    selected_submenu = 0;
    nested_selected = 0;

    ui_dirty = true;
}

static void open_selected_feature(void)
{
    if (es_feature_get(selected_item) == NULL)
        return;

    selected_submenu = 0;

    current_screen = SCREEN_FEATURE;

    ui_dirty = true;
}

static void return_to_feature_menu(void)
{
    current_screen = SCREEN_FEATURE;
    nested_selected = 0;

    ui_dirty = true;
}

/* =========================================================
   PET NAVIGATION
   ========================================================= */

static void open_pet_creator(void)
{
    nested_selected = 0;

    current_screen = SCREEN_PET_CREATOR;

    ui_dirty = true;
}

static void open_pet_library(void)
{
    nested_selected = 0;

    current_screen = SCREEN_PET_LIBRARY;

    ui_dirty = true;
}

static void open_pet_preview(void)
{
    if (!pet_initialized)
        return;

    current_screen = SCREEN_PET_PREVIEW;

    ui_dirty = true;
}

static void open_selected_pet_section(void)
{
    switch (nested_selected)
    {
        case ES_PET_CREATOR_ANIMATIONS:
            nested_selected = 0;
            current_screen = SCREEN_PET_ANIMATIONS;
            break;

        case ES_PET_CREATOR_SETTINGS:
            nested_selected = 0;
            current_screen = SCREEN_PET_SETTINGS;
            break;

        case ES_PET_CREATOR_SAVE:
            current_screen = SCREEN_PET_SAVE;
            break;

        default:
            return;
    }

    ui_dirty = true;
}

static void open_selected_pet_animation(void)
{
    if (
        nested_selected < 0 ||
        nested_selected >=
            es_pet_creator_animation_count()
    )
        return;

    selected_pet_animation = nested_selected;

    current_screen = SCREEN_PET_SPRITE_EDITOR;

    ui_dirty = true;
}

static void open_selected_pet_setting(void)
{
    switch (nested_selected)
    {
        case 0:
            current_screen = SCREEN_PET_SLEEP_SETTINGS;
            break;

        case 1:
            nested_selected = 0;

            if (pet_initialized)
            {
                ui_set_pet_walking_type(
                    active_pet.walking_type
                );
            }

            current_screen = SCREEN_PET_WALKING_TYPES;
            break;

        default:
            return;
    }

    ui_dirty = true;
}

static void return_from_pet_screen(void)
{
    switch (current_screen)
    {
        case SCREEN_PET_CREATOR:
        case SCREEN_PET_LIBRARY:
            return_to_feature_menu();
            break;

        case SCREEN_PET_ANIMATIONS:
        case SCREEN_PET_SETTINGS:
        case SCREEN_PET_SAVE:
            current_screen = SCREEN_PET_CREATOR;
            nested_selected = 0;
            break;

        case SCREEN_PET_WALKING_TYPES:
        case SCREEN_PET_SLEEP_SETTINGS:
            current_screen = SCREEN_PET_SETTINGS;
            nested_selected = 0;
            break;

        case SCREEN_PET_SPRITE_EDITOR:
            current_screen = SCREEN_PET_ANIMATIONS;
            nested_selected = selected_pet_animation;
            break;

        case SCREEN_PET_PREVIEW:
            current_screen = SCREEN_PET_CREATOR;
            break;

        default:
            return_to_feature_menu();
            break;
    }

    ui_dirty = true;
}

/* =========================================================
   FEATURE SUBMENU SWITCHES
   ========================================================= */

/*
 * Determines whether a submenu entry is a switch.
 *
 * Pet Creator and Pet Library are navigation entries.
 * Game Forwarders are also navigation entries.
 * Planned features cannot be switched on yet.
 */
static bool submenu_item_has_switch(
    int feature_id,
    int item_id
)
{
    if (!es_feature_is_valid(feature_id))
        return false;

    if (
        feature_id == FEATURE_PETS ||
        feature_id == FEATURE_GAME_FORWARDERS
    )
        return false;

    const ES_SubmenuItem *item =
        es_submenu_get(feature_id, item_id);

    if (item == NULL || item->status == NULL)
        return false;

    return strcmp(item->status, "Planned") != 0;
}

static void toggle_selected_submenu(void)
{
    if (
        !submenu_item_has_switch(
            selected_item,
            selected_submenu
        )
    )
        return;

    int count =
        es_submenu_count(selected_item);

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
   OPEN SELECTED FEATURE SUBMENU
   ========================================================= */

static void open_selected_submenu(void)
{
    if (selected_item != FEATURE_PETS)
        return;

    switch (selected_submenu)
    {
        case 0:
            open_pet_creator();
            break;

        case 1:
            open_pet_library();
            break;

        default:
            break;
    }
}

/* =========================================================
   TODO SCREEN
   ========================================================= */

static void open_todo_screen(void)
{
    todo_selected = 0;
    todo_scroll = 0;

    current_screen = SCREEN_TODO;

    ui_dirty = true;
}

static void return_from_todo(void)
{
    return_to_main_menu();
}

/* =========================================================
   CHANGELOG SCREEN
   ========================================================= */

static void return_from_changelog(void)
{
    return_to_main_menu();
}

/* =========================================================
   MAIN MENU INPUT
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
   FEATURE MENU INPUT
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
    {
        if (selected_item == FEATURE_PETS)
        {
            open_selected_submenu();
        }
        else
        {
            toggle_selected_submenu();
        }
    }

    if (keys & KEY_B)
        return_to_main_menu();
}

/* =========================================================
   PET MENU INPUT
   ========================================================= */

static void handle_pet_creator_input(u32 keys)
{
    if (keys & KEY_UP)
        move_nested_selection(-1);

    if (keys & KEY_DOWN)
        move_nested_selection(1);

    if (keys & KEY_A)
        open_selected_pet_section();

    if (keys & KEY_Y)
        open_pet_preview();

    if (keys & KEY_B)
        return_from_pet_screen();
}

static void handle_pet_animations_input(u32 keys)
{
    if (keys & KEY_UP)
        move_nested_selection(-1);

    if (keys & KEY_DOWN)
        move_nested_selection(1);

    if (keys & KEY_A)
        open_selected_pet_animation();

    if (keys & KEY_B)
        return_from_pet_screen();
}

static void handle_pet_settings_input(u32 keys)
{
    if (keys & KEY_UP)
        move_nested_selection(-1);

    if (keys & KEY_DOWN)
        move_nested_selection(1);

    if (keys & KEY_A)
        open_selected_pet_setting();

    if (keys & KEY_B)
        return_from_pet_screen();
}

static void handle_pet_walking_types_input(u32 keys)
{
    if (keys & KEY_UP)
        move_nested_selection(-1);

    if (keys & KEY_DOWN)
        move_nested_selection(1);

    if (keys & KEY_A)
    {
        if (pet_initialized)
        {
            if (
                nested_selected >= ES_PET_WALK_GROUND &&
                nested_selected <= ES_PET_WALK_HANGING
            )
            {
                active_pet.walking_type =
                    (ES_PetWalkingType)nested_selected;

                ui_set_pet_walking_type(
                    active_pet.walking_type
                );

                pet_runtime.position_x = 0.0f;
            }
        }

        ui_dirty = true;
    }

    if (keys & KEY_B)
        return_from_pet_screen();
}

static void handle_pet_library_input(u32 keys)
{
    /*
     * Pet selection and deletion will be implemented
     * together with persistent pet storage.
     */

    if (keys & KEY_B)
        return_from_pet_screen();
}

static void handle_pet_save_input(u32 keys)
{
    /*
     * Saving will be implemented together with
     * persistent pet storage.
     */

    if (keys & KEY_B)
        return_from_pet_screen();
}

static void handle_pet_editor_input(u32 keys)
{
    /*
     * Sprite editing and transformation tools
     * will be connected in a later implementation step.
     */

    if (keys & KEY_B)
        return_from_pet_screen();
}

static void handle_pet_preview_input(u32 keys)
{
    if (keys & KEY_B)
        return_from_pet_screen();
}

/* =========================================================
   TODO INPUT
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
   CHANGELOG INPUT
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
   SCREEN INPUT DISPATCH
   ========================================================= */

static void handle_screen_input(u32 keys)
{
    switch (current_screen)
    {
        case SCREEN_MAIN_MENU:
            handle_main_menu_input(keys);
            break;

        case SCREEN_FEATURE:
            handle_feature_input(keys);
            break;

        case SCREEN_TODO:
            handle_todo_input(keys);
            break;

        case SCREEN_CHANGELOG:
            handle_changelog_input(keys);
            break;

        case SCREEN_PET_CREATOR:
            handle_pet_creator_input(keys);
            break;

        case SCREEN_PET_ANIMATIONS:
            handle_pet_animations_input(keys);
            break;

        case SCREEN_PET_SETTINGS:
            handle_pet_settings_input(keys);
            break;

        case SCREEN_PET_WALKING_TYPES:
            handle_pet_walking_types_input(keys);
            break;

        case SCREEN_PET_LIBRARY:
            handle_pet_library_input(keys);
            break;

        case SCREEN_PET_SAVE:
            handle_pet_save_input(keys);
            break;

        case SCREEN_PET_SPRITE_EDITOR:
        case SCREEN_PET_SLEEP_SETTINGS:
            handle_pet_editor_input(keys);
            break;

        case SCREEN_PET_PREVIEW:
            handle_pet_preview_input(keys);
            break;

        default:
            return_to_main_menu();
            break;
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

            if (current_screen == SCREEN_PET_PREVIEW)
            {
                /*
                 * Pet preview interaction area.
                 */

                if (
                    pet_initialized &&
                    x >= 160 && x <= 305 &&
                    y >= 90 && y <= 165
                )
                {
                    ES_PetRuntime_Touch(
                        &pet_runtime
                    );

                    ui_dirty = true;
                }
            }
            else if (
                current_screen == SCREEN_MAIN_MENU &&
                pet_contains_touch(x, y)
            )
            {
                /*
                 * Touching the pet triggers
                 * its reaction or wakes it up.
                 */

                ES_PetRuntime_Touch(
                    &pet_runtime
                );

                ui_dirty = true;
            }
            else if (x >= 10 && x <= 310)
            {
                if (current_screen == SCREEN_MAIN_MENU)
                {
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

                        if (row >= 0 && row < count)
                        {
                            selected_submenu = row;

                            ui_set_submenu_selection(
                                selected_submenu
                            );

                            int switch_item = -1;

                            if (
                                submenu_item_has_switch(
                                    selected_item,
                                    selected_submenu
                                )
                            )
                            {
                                switch_item =
                                    ui_submenu_toggle_get_hit(
                                        selected_item,
                                        x,
                                        y
                                    );
                            }

                            if (switch_item >= 0)
                            {
                                selected_submenu = switch_item;

                                ui_set_submenu_selection(
                                    selected_submenu
                                );

                                toggle_selected_submenu();
                            }
                            else
                            {
                                open_selected_submenu();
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
   SCREEN RENDERING
   ========================================================= */

static void render_current_screen(void)
{
    switch (current_screen)
    {
        case SCREEN_MAIN_MENU:
            ui_render_with_pet(
                selected_item,
                false,
                main_scroll,
                pet_initialized ? &pet_runtime : NULL
            );
            break;

        case SCREEN_FEATURE:
            ui_render(
                selected_item,
                true,
                main_scroll
            );
            break;

        case SCREEN_TODO:
            ui_render_todo(
                todo_selected,
                todo_scroll
            );
            break;

        case SCREEN_CHANGELOG:
            ui_render_changelog(
                changelog_version,
                changelog_scroll
            );
            break;

        case SCREEN_PET_CREATOR:
            ui_render_pet_creator(
                nested_selected
            );
            break;

        case SCREEN_PET_ANIMATIONS:
            ui_render_pet_animations(
                nested_selected
            );
            break;

        case SCREEN_PET_SETTINGS:
            ui_render_pet_settings(
                nested_selected
            );
            break;

        case SCREEN_PET_WALKING_TYPES:
            ui_render_pet_walking_types(
                nested_selected
            );
            break;

        case SCREEN_PET_LIBRARY:
            ui_render_pet_library(
                nested_selected
            );
            break;

        case SCREEN_PET_SAVE:
            ui_render_pet_save();
            break;

        case SCREEN_PET_SPRITE_EDITOR:
            ui_render_pet_sprite_editor(
                selected_pet_animation
            );
            break;

        case SCREEN_PET_SLEEP_SETTINGS:
            ui_render_pet_sleep_settings();
            break;

        case SCREEN_PET_PREVIEW:
            if (pet_initialized)
            {
                ui_render_pet_preview(
                    FEATURE_PETS,
                    &pet_runtime
                );
            }
            break;

        default:
            ui_render(
                selected_item,
                false,
                main_scroll
            );
            break;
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

    if (!ui_init())
    {
        gfxExit();
        return 1;
    }

    initialize_pet_system();

    while (aptMainLoop())
    {
        hidScanInput();

        u32 keys_down = hidKeysDown();
        u32 keys_held = hidKeysHeld();
        u32 keys_up = hidKeysUp();

        if (keys_down & KEY_START)
            break;

        handle_screen_input(keys_down);

        handle_menu_touch(
            keys_down,
            keys_held,
            keys_up
        );

        ui_set_submenu_selection(
            selected_submenu
        );

        update_pet_system();

        if (ui_dirty)
        {
            render_current_screen();
            ui_dirty = false;
        }

        gspWaitForVBlank();
    }

    cleanup_pet_system();

    ui_exit();

    gfxExit();

    return 0;
}
