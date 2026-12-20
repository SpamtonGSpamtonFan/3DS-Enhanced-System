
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

static int selected_item = 0;
static bool feature_open = false;

/* Move the menu selection. */
static void move_selection(int direction)
{
    selected_item += direction;

    if (selected_item < 0)
    {
        selected_item = UI_MENU_COUNT - 1;
    }

    if (selected_item >= UI_MENU_COUNT)
    {
        selected_item = 0;
    }
}

/* Handle touchscreen input on the lower screen. */
static void handle_touch(void)
{
    touchPosition touch;
    hidTouchRead(&touch);

    const int first_item_y = 57;
    const int item_spacing = 29;
    const int item_height = 25;

    for (int i = 0; i < UI_MENU_COUNT; i++)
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
            feature_open = true;
            return;
        }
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

        if (!feature_open)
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
                feature_open = true;
            }

            if (keys & KEY_TOUCH)
            {
                handle_touch();
            }
        }
        else
        {
            if (keys & KEY_B)
            {
                feature_open = false;
            }
        }

        if (keys & KEY_START)
        {
            break;
        }

        ui_render(selected_item, feature_open);

        gspWaitForVBlank();
    }

    ui_exit();
    gfxExit();

    return 0;
}
