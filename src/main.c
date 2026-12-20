
/*
 * 3DS Enhanced System (3DS-ES)
 * Main Application
 *
 * Target: Original Nintendo 2DS
 * Version: 0.1.0
 */

#include <3ds.h>
#include <stdbool.h>

#include "ui.h"

/* Application screens */
typedef enum
{
    SCREEN_MAIN_MENU = 0,
    SCREEN_FEATURE
} AppScreen;

/* Application state */
static AppScreen current_screen = SCREEN_MAIN_MENU;
static int selected_item = 0;

/* Move selection through the main menu. */
static void move_selection(int direction)
{
    selected_item += direction;

    if (selected_item < 0)
    {
        selected_item = FEATURE_COUNT - 1;
    }

    if (selected_item >= FEATURE_COUNT)
    {
        selected_item = 0;
    }
}

/* Open the selected feature. */
static void open_selected_feature(void)
{
    if (es_feature_get(selected_item) == NULL)
    {
        return;
    }

    current_screen = SCREEN_FEATURE;
}

/* Return to the main menu. */
static void return_to_main_menu(void)
{
    current_screen = SCREEN_MAIN_MENU;
}

/* Handle touchscreen selection. */
static void handle_touch(void)
{
    touchPosition touch;
    hidTouchRead(&touch);

    const int first_item_y = 57;
    const int item_spacing = 29;
    const int item_height = 25;

    for (int i = 0; i < FEATURE_COUNT; i++)
    {
        int item_y = first_item_y + (i * item_spacing);

        if (
            touch.px >= 12 &&
            touch.px <= 308 &&
            touch.py >= item_y &&
            touch.py < item_y + item_height
        )
        {
            selected_item = i;
            open_selected_feature();
            return;
        }
    }
}

/* Handle main menu input. */
static void handle_main_menu_input(u32 keys)
{
    if (keys & KEY_UP)
    {
        move_selection(-1);
    }

    if (keys & KEY_DOWN)
    {
        move_selection(1);
    }

    if (keys & KEY_A)
    {
        open_selected_feature();
    }

    if (keys & KEY_TOUCH)
    {
        handle_touch();
    }
}

/* Handle feature screen input. */
static void handle_feature_input(u32 keys)
{
    if (keys & KEY_B)
    {
        return_to_main_menu();
    }
}

/* Main application entry point. */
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

    while (aptMainLoop())
    {
        hidScanInput();

        u32 keys = hidKeysDown();

        if (keys & KEY_START)
        {
            break;
        }

        switch (current_screen)
        {
            case SCREEN_MAIN_MENU:
                handle_main_menu_input(keys);
                break;

            case SCREEN_FEATURE:
                handle_feature_input(keys);
                break;

            default:
                return_to_main_menu();
                break;
        }

        ui_render(
            selected_item,
            current_screen == SCREEN_FEATURE
        );

        gspWaitForVBlank();
    }

    ui_exit();
    gfxExit();

    return 0;
}
