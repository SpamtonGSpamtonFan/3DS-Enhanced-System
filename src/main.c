
/*
 * 3DS Enhanced System (3DS-ES)
 * Initial Homebrew Test Application
 *
 * Target: Original Nintendo 2DS
 */

#include <3ds.h>
#include <stdio.h>

int main(int argc, char* argv[])
{
    (void)argc;
    (void)argv;

    gfxInitDefault();

    consoleInit(GFX_TOP, NULL);

    printf("3DS Enhanced System\n");
    printf("===================\n\n");

    printf("Development Test\n");
    printf("System: Nintendo 3DS\n");
    printf("Project: 3DS-ES\n\n");

    printf("Build status: Running\n\n");
    printf("Press START to exit.");

    while (aptMainLoop())
    {
        hidScanInput();

        u32 keys = hidKeysDown();

        if (keys & KEY_START)
        {
            break;
        }

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();

    return 0;
}
