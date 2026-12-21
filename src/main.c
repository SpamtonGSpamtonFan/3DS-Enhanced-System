
/*
 * 3DS Enhanced System (3DS-ES)
 * Main Application
 *
 * Target: Original Nintendo 2DS
 * Version: 0.2.0
 */

#include <3ds.h>
#include <stdbool.h>
#include <stdlib.h>

#include "ui.h"
#include "pet.h"

#define MAIN_VISIBLE_ITEMS 4
#define MAIN_ITEM_Y 58
#define MAIN_ITEM_HEIGHT 38

typedef enum
{
    SCREEN_MAIN_MENU = 0,
    SCREEN_FEATURE,
    SCREEN_PET_PREVIEW
} AppScreen;

static AppScreen current_screen = SCREEN_MAIN_MENU;

static int selected_item = 0;
static int selected_submenu = 0;
static int main_scroll = 0;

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
   FEATURE SWITCHES
   ========================================================= */

static void toggle_selected_feature(void)
{
    if (!es_feature_is_valid(selected_item))
        return;

    ui_feature_toggle(selected_item);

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

static void open_pet_preview(void)
{
    ES_PetRuntime_Init(&pet_runtime, &test_pet);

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

    /*
     * X toggles the currently selected feature.
     */
    if (keys & KEY_X)
        toggle_selected_feature();

    /*
     * A opens the selected feature.
     */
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

    if (keys & KEY_A)
        open_selected_submenu();

    if (keys & KEY_B)
        return_to_main_menu();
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
    /*
     * Touch started.
     */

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

    /*
     * Touch held: scrolling.
     */

    if (touch_active && (held & KEY_TOUCH))
    {
        touchPosition touch;

        hidTouchRead(&touch);

        int difference = touch.py - touch_start_y;

        if (difference > 18 || difference < -18)
            touch_moved = true;

        if (
            touch_moved &&
            current_screen == SCREEN_MAIN_MENU
        )
        {
            int movement = touch.py - touch_last_y;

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
    }

    /*
     * Touch released.
     */

    if (touch_active && (up & KEY_TOUCH))
    {
        if (!touch_moved)
        {
            int x = touch_start_x;
            int y = touch_start_y;

            if (
                x >= 10 &&
                x <= 310
            )
            {
                /* MAIN MENU */

                if (current_screen == SCREEN_MAIN_MENU)
                {
                    int row =
                        (y - MAIN_ITEM_Y) / MAIN_ITEM_HEIGHT;

                    if (
                        y >= MAIN_ITEM_Y &&
                        row >= 0 &&
                        row < MAIN_VISIBLE_ITEMS
                    )
                    {
                        int item = main_scroll + row;

                        if (item < FEATURE_COUNT)
                        {
                            /*
                             * Select the touched feature.
                             */

                            selected_item = item;

                            keep_selection_visible();

                            /*
                             * Check whether the switch
                             * or the card was touched.
                             */

                            int switch_item =
                                ui_feature_toggle_get_hit(
                                    x,
                                    y,
                                    main_scroll
                                );

                            if (switch_item >= 0)
                            {
                                selected_item = switch_item;

                                toggle_selected_feature();
                            }
                            else
                            {
                                open_selected_feature();
                            }
                        }
                    }
                }

                /* FEATURE MENU */

                else if (current_screen == SCREEN_FEATURE)
                {
                    int row = (y - 58) / 53;

                    if (
                        y >= 58 &&
                        row >= 0 &&
                        row < es_submenu_count(selected_item)
                    )
                    {
                        selected_submenu = row;

                        ui_dirty = true;

                        open_selected_submenu();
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

    /* =====================================================
       APPLICATION LOOP
       ===================================================== */

    while (aptMainLoop())
    {
        hidScanInput();

        u32 keys_down = hidKeysDown();
        u32 keys_held = hidKeysHeld();
        u32 keys_up = hidKeysUp();

        if (keys_down & KEY_START)
            break;

        /* SCREEN INPUT */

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

            default:

                return_to_main_menu();

                break;
        }

        /* TOUCH INPUT */

        if (current_screen != SCREEN_PET_PREVIEW)
        {
            handle_menu_touch(
                keys_down,
                keys_held,
                keys_up
            );
        }

        /* UPDATE SUBMENU SELECTION */

        ui_set_submenu_selection(
            selected_submenu
        );

        /* PET PREVIEW */

        if (current_screen == SCREEN_PET_PREVIEW)
        {
            u64 current_time = osGetTime();

            float delta_seconds =
                (float)(current_time - previous_time) / 1000.0f;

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

        /* NORMAL UI */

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

    /* =====================================================
       SHUTDOWN
       ===================================================== */

    ui_exit();

    gfxExit();

    return 0;
}
