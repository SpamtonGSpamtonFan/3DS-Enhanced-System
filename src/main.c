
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

typedef enum
{
    SCREEN_MAIN_MENU = 0,
    SCREEN_FEATURE
} AppScreen;

static AppScreen current_screen = SCREEN_MAIN_MENU;

static int selected_item = 0;
static int selected_submenu = 0;

static void move_main_selection(int direction)
{
    selected_item += direction;

    if (selected_item < 0)
        selected_item = FEATURE_COUNT - 1;

    if (selected_item >= FEATURE_COUNT)
        selected_item = 0;
}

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
}

static void open_selected_feature(void)
{
    if (es_feature_get(selected_item) == NULL)
        return;

    selected_submenu = 0;
    current_screen = SCREEN_FEATURE;
}

static void return_to_main_menu(void)
{
    current_screen = SCREEN_MAIN_MENU;
    selected_submenu = 0;
}

static void handle_main_menu_touch(void)
{
    touchPosition touch;
    hidTouchRead(&touch);

    const int first_item_y = 52;
    const int item_spacing = 25;
    const int item_height = 22;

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

static void handle_main_menu_input(u32 keys)
{
    if (keys & KEY_UP)
        move_main_selection(-1);

    if (keys & KEY_DOWN)
        move_main_selection(1);

    if (keys & KEY_A)
        open_selected_feature();

    if (keys & KEY_TOUCH)
        handle_main_menu_touch();
}

static void handle_feature_input(u32 keys)
{
    if (keys & KEY_UP)
        move_submenu_selection(-1);

    if (keys & KEY_DOWN)
        move_submenu_selection(1);

    if (keys & KEY_B)
        return_to_main_menu();
}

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
            break;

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

        ui_set_submenu_selection(selected_submenu);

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
