
/*
 * 3DS Enhanced System (3DS-ES)
 * Main User Interface
 *
 * Target: Original Nintendo 2DS
 * Version: 0.1.0
 */

#include <3ds.h>
#include <stdio.h>
#include <stdbool.h>

#define MENU_COUNT 6

typedef struct
{
    const char *title;
    const char *description;
    const char *detail;
} MenuItem;

static const MenuItem menuItems[MENU_COUNT] =
{
    {
        "HOME Menu",
        "Icons and folders",
        "Expand HOME Menu icon limits and improve folder handling."
    },
    {
        "Badge Manager",
        "Manage your badges",
        "Support for expanded badge collections and storage."
    },
    {
        "System Settings",
        "Storage and network",
        "Improved storage units and saved proxy profiles."
    },
    {
        "Screen Streaming",
        "Connect other devices",
        "Explore wireless streaming to computers and mobile devices."
    },
    {
        "Discord",
        "Account connection",
        "Link a Discord account using official OAuth authorization."
    },
    {
        "System Updates",
        "Over-the-air updates",
        "Check for and install verified 3DS-ES updates."
    }
};

static PrintConsole topScreen;
static PrintConsole bottomScreen;

static int selectedItem = 0;
static bool featureOpen = false;

/* Draw the upper screen. */
static void drawTopScreen(void)
{
    consoleSelect(&topScreen);
    consoleClear();

    printf("\n");
    printf("        3DS-ES\n");
    printf("  ENHANCED SYSTEM\n");

    printf("\n");
    printf("--------------------------------\n");

    printf("\n");
    printf("  Version: 0.1.0\n");
    printf("  Device: Nintendo 2DS\n");

    printf("\n");
    printf("--------------------------------\n");

    printf("\n");
    printf("  CURRENT SECTION\n\n");

    printf("  %s\n", menuItems[selectedItem].title);

    printf("\n");
    printf("  %s\n", menuItems[selectedItem].description);

    printf("\n");
    printf("--------------------------------\n");

    printf("\n");
    printf("  3DS-ES Development Build\n");
}

/* Draw the lower screen. */
static void drawBottomScreen(void)
{
    consoleSelect(&bottomScreen);
    consoleClear();

    printf("\n");
    printf("  3DS-ES\n");
    printf("  MAIN MENU\n");

    printf("\n");
    printf("  Select a feature:\n");

    printf("\n");

    for (int i = 0; i < MENU_COUNT; i++)
    {
        if (i == selectedItem)
        {
            printf("  > %s\n\n", menuItems[i].title);
        }
        else
        {
            printf("    %s\n\n", menuItems[i].title);
        }
    }

    printf("\n");
    printf("--------------------------------\n");

    printf("  UP/DOWN: Navigate\n");
    printf("  A: Open    B: Back\n");
    printf("  START: Exit\n");
}

/* Draw an individual feature page. */
static void drawFeatureScreen(void)
{
    consoleSelect(&bottomScreen);
    consoleClear();

    printf("\n");
    printf("  3DS-ES\n");
    printf("  FEATURE INFORMATION\n");

    printf("\n");
    printf("--------------------------------\n");

    printf("\n");
    printf("  %s\n", menuItems[selectedItem].title);

    printf("\n");
    printf("  %s\n", menuItems[selectedItem].description);

    printf("\n");
    printf("  %s\n", menuItems[selectedItem].detail);

    printf("\n");
    printf("--------------------------------\n");

    printf("\n");
    printf("  This feature is not\n");
    printf("  implemented yet.\n");

    printf("\n");
    printf("  Press B to return.");
}

/* Update both screens. */
static void renderInterface(void)
{
    drawTopScreen();

    if (featureOpen)
    {
        drawFeatureScreen();
    }
    else
    {
        drawBottomScreen();
    }
}

int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    gfxInitDefault();
    gfxSet3D(false);

    consoleInit(GFX_TOP, &topScreen);
    consoleInit(GFX_BOTTOM, &bottomScreen);

    renderInterface();

    while (aptMainLoop())
    {
        hidScanInput();

        u32 keys = hidKeysDown();

        bool redraw = false;

        if (!featureOpen)
        {
            if (keys & KEY_UP)
            {
                selectedItem--;

                if (selectedItem < 0)
                {
                    selectedItem = MENU_COUNT - 1;
                }

                redraw = true;
            }

            if (keys & KEY_DOWN)
            {
                selectedItem++;

                if (selectedItem >= MENU_COUNT)
                {
                    selectedItem = 0;
                }

                redraw = true;
            }

            if (keys & KEY_A)
            {
                featureOpen = true;
                redraw = true;
            }

            if (keys & KEY_TOUCH)
            {
                touchPosition touch;
                hidTouchRead(&touch);

                int row = touch.py / 8;

                for (int i = 0; i < MENU_COUNT; i++)
                {
                    int itemRow = 6 + (i * 2);

                    if (row == itemRow)
                    {
                        selectedItem = i;
                        featureOpen = true;
                        redraw = true;
                        break;
                    }
                }
            }
        }
        else
        {
            if (keys & KEY_B)
            {
                featureOpen = false;
                redraw = true;
            }
        }

        if (keys & KEY_START)
        {
            break;
        }

        if (redraw)
        {
            renderInterface();
        }

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();

    return 0;
}
