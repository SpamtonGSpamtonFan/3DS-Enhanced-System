
#ifndef ES_PET_SPRITE_H
#define ES_PET_SPRITE_H

#include <3ds.h>
#include <citro2d.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "./pet.h"

/*
 * 3DS Enhanced System (3DS-ES)
 * Default turquoise plus mascot
 *
 * Sprite size: 32x32 pixels
 */

#define ES_PET_SPRITE_WIDTH  32
#define ES_PET_SPRITE_HEIGHT 32
#define ES_PET_SPRITE_PIXELS (ES_PET_SPRITE_WIDTH * ES_PET_SPRITE_HEIGHT)

/* Mascot palette */

#define ES_PET_COLOR_OUTLINE C2D_Color32(12, 23, 39, 255)
#define ES_PET_COLOR_MAIN    C2D_Color32(35, 205, 190, 255)
#define ES_PET_COLOR_LIGHT   C2D_Color32(105, 245, 225, 255)
#define ES_PET_COLOR_DARK    C2D_Color32(20, 145, 145, 255)
#define ES_PET_COLOR_FACE    C2D_Color32(12, 35, 48, 255)

/* Animation poses */

typedef enum
{
    ES_PET_SPRITE_STAND = 0,
    ES_PET_SPRITE_WALK_A,
    ES_PET_SPRITE_WALK_B,
    ES_PET_SPRITE_SLEEP,
    ES_PET_SPRITE_WAKE,
    ES_PET_SPRITE_REACT,
    ES_PET_SPRITE_IDLE

} ES_PetSpritePose;

/* Pixel helpers */

static inline void ES_PetSprite_SetPixel(
    uint32_t *pixels,
    int x,
    int y,
    uint32_t color
)
{
    if (pixels == NULL)
        return;

    if (x < 0 || x >= ES_PET_SPRITE_WIDTH)
        return;

    if (y < 0 || y >= ES_PET_SPRITE_HEIGHT)
        return;

    pixels[y * ES_PET_SPRITE_WIDTH + x] = color;
}

static inline void ES_PetSprite_Rect(
    uint32_t *pixels,
    int x,
    int y,
    int width,
    int height,
    uint32_t color
)
{
    for (int py = y; py < y + height; py++)
    {
        for (int px = x; px < x + width; px++)
        {
            ES_PetSprite_SetPixel(
                pixels, px, py, color
            );
        }
    }
}

/* Draw the plus-shaped body */

static inline void ES_PetSprite_DrawBody(
    uint32_t *pixels
)
{
    /* Dark outline */

    ES_PetSprite_Rect(
        pixels, 10, 2, 12, 28,
        ES_PET_COLOR_OUTLINE
    );

    ES_PetSprite_Rect(
        pixels, 2, 10, 28, 12,
        ES_PET_COLOR_OUTLINE
    );

    /* Turquoise interior */

    ES_PetSprite_Rect(
        pixels, 12, 4, 8, 24,
        ES_PET_COLOR_MAIN
    );

    ES_PetSprite_Rect(
        pixels, 4, 12, 24, 8,
        ES_PET_COLOR_MAIN
    );

    /* Subtle highlights */

    ES_PetSprite_Rect(
        pixels, 13, 5, 2, 5,
        ES_PET_COLOR_LIGHT
    );

    ES_PetSprite_Rect(
        pixels, 5, 13, 5, 2,
        ES_PET_COLOR_LIGHT
    );

    /* Lower shading */

    ES_PetSprite_Rect(
        pixels, 17, 22, 2, 5,
        ES_PET_COLOR_DARK
    );

    ES_PetSprite_Rect(
        pixels, 22, 17, 5, 2,
        ES_PET_COLOR_DARK
    );
}

/* Draw arms and legs */

static inline void ES_PetSprite_DrawLimbs(
    uint32_t *pixels,
    ES_PetSpritePose pose
)
{
    int left_arm_y = 14;
    int right_arm_y = 14;

    int left_leg_offset = 0;
    int right_leg_offset = 0;

    if (pose == ES_PET_SPRITE_WALK_A)
    {
        left_arm_y = 12;
        right_arm_y = 16;

        left_leg_offset = -2;
        right_leg_offset = 2;
    }
    else if (pose == ES_PET_SPRITE_WALK_B)
    {
        left_arm_y = 16;
        right_arm_y = 12;

        left_leg_offset = 2;
        right_leg_offset = -2;
    }
    else if (pose == ES_PET_SPRITE_SLEEP)
    {
        left_arm_y = 18;
        right_arm_y = 18;
    }

    /* Arms */

    ES_PetSprite_Rect(
        pixels, 0, left_arm_y, 4, 3,
        ES_PET_COLOR_OUTLINE
    );

    ES_PetSprite_Rect(
        pixels, 28, right_arm_y, 4, 3,
        ES_PET_COLOR_OUTLINE
    );

    ES_PetSprite_Rect(
        pixels, 1, left_arm_y + 1, 3, 1,
        ES_PET_COLOR_MAIN
    );

    ES_PetSprite_Rect(
        pixels, 28, right_arm_y + 1, 3, 1,
        ES_PET_COLOR_MAIN
    );

    /* Legs */

    ES_PetSprite_Rect(
        pixels, 10 + left_leg_offset, 28, 4, 4,
        ES_PET_COLOR_OUTLINE
    );

    ES_PetSprite_Rect(
        pixels, 18 + right_leg_offset, 28, 4, 4,
        ES_PET_COLOR_OUTLINE
    );

    ES_PetSprite_Rect(
        pixels, 11 + left_leg_offset, 29, 2, 2,
        ES_PET_COLOR_DARK
    );

    ES_PetSprite_Rect(
        pixels, 19 + right_leg_offset, 29, 2, 2,
        ES_PET_COLOR_DARK
    );
}

/* Draw the face */

static inline void ES_PetSprite_DrawFace(
    uint32_t *pixels,
    ES_PetSpritePose pose
)
{
    if (pose == ES_PET_SPRITE_SLEEP)
    {
        ES_PetSprite_Rect(
            pixels, 12, 14, 3, 1,
            ES_PET_COLOR_FACE
        );

        ES_PetSprite_Rect(
            pixels, 18, 14, 3, 1,
            ES_PET_COLOR_FACE
        );

        ES_PetSprite_SetPixel(
            pixels, 16, 17,
            ES_PET_COLOR_FACE
        );

        return;
    }

    if (pose == ES_PET_SPRITE_REACT)
    {
        ES_PetSprite_Rect(
            pixels, 12, 13, 2, 3,
            ES_PET_COLOR_FACE
        );

        ES_PetSprite_Rect(
            pixels, 18, 13, 2, 3,
            ES_PET_COLOR_FACE
        );

        ES_PetSprite_Rect(
            pixels, 15, 17, 3, 2,
            ES_PET_COLOR_FACE
        );

        return;
    }

    if (pose == ES_PET_SPRITE_WAKE)
    {
        ES_PetSprite_Rect(
            pixels, 12, 12, 3, 4,
            ES_PET_COLOR_FACE
        );

        ES_PetSprite_Rect(
            pixels, 18, 12, 3, 4,
            ES_PET_COLOR_FACE
        );

        ES_PetSprite_SetPixel(
            pixels, 16, 18,
            ES_PET_COLOR_FACE
        );

        return;
    }

    if (pose == ES_PET_SPRITE_IDLE)
    {
        ES_PetSprite_Rect(
            pixels, 12, 14, 3, 1,
            ES_PET_COLOR_FACE
        );

        ES_PetSprite_Rect(
            pixels, 18, 14, 3, 1,
            ES_PET_COLOR_FACE
        );
    }
    else
    {
        ES_PetSprite_Rect(
            pixels, 12, 13, 2, 3,
            ES_PET_COLOR_FACE
        );

        ES_PetSprite_Rect(
            pixels, 18, 13, 2, 3,
            ES_PET_COLOR_FACE
        );
    }

    /* Friendly smile */

    ES_PetSprite_SetPixel(
        pixels, 15, 18,
        ES_PET_COLOR_FACE
    );

    ES_PetSprite_SetPixel(
        pixels, 16, 19,
        ES_PET_COLOR_FACE
    );

    ES_PetSprite_SetPixel(
        pixels, 17, 18,
        ES_PET_COLOR_FACE
    );
}

/* Build one complete sprite frame */

static inline void ES_PetSprite_Build(
    uint32_t *pixels,
    ES_PetSpritePose pose
)
{
    if (pixels == NULL)
        return;

    memset(
        pixels,
        0,
        sizeof(uint32_t) * ES_PET_SPRITE_PIXELS
    );

    /*
     * Draw order:
     * 1. Body
     * 2. Arms and legs
     * 3. Face
     *
     * This keeps the limbs visible
     * in front of the body.
     */

    ES_PetSprite_DrawBody(pixels);
    ES_PetSprite_DrawLimbs(pixels, pose);
    ES_PetSprite_DrawFace(pixels, pose);
}

/* Add one frame to an animation */

static inline bool ES_PetSprite_AddFrame(
    ES_Pet *pet,
    ES_PetAnimationType animation,
    ES_PetSpritePose pose
)
{
    uint32_t pixels[ES_PET_SPRITE_PIXELS];

    ES_PetSprite_Build(pixels, pose);

    return ES_Pet_AddAnimationFrame(
        pet,
        animation,
        pixels
    );
}

/* Create the complete default mascot */

static inline bool ES_PetSprite_Create(ES_Pet *pet)
{
    size_t idle_index = 0;

    if (pet == NULL)
        return false;

    if (
        pet->width != ES_PET_SPRITE_WIDTH ||
        pet->height != ES_PET_SPRITE_HEIGHT
    )
        return false;

    /* Standing */

    if (!ES_PetSprite_AddFrame(
        pet,
        ES_PET_ANIM_STAND,
        ES_PET_SPRITE_STAND
    ))
        return false;

    /* Walking */

    if (!ES_PetSprite_AddFrame(
        pet,
        ES_PET_ANIM_WALK,
        ES_PET_SPRITE_WALK_A
    ))
        return false;

    if (!ES_PetSprite_AddFrame(
        pet,
        ES_PET_ANIM_WALK,
        ES_PET_SPRITE_WALK_B
    ))
        return false;

    /* Sleeping */

    if (!ES_PetSprite_AddFrame(
        pet,
        ES_PET_ANIM_SLEEP,
        ES_PET_SPRITE_SLEEP
    ))
        return false;

    /* Waking up */

    if (!ES_PetSprite_AddFrame(
        pet,
        ES_PET_ANIM_WAKEUP,
        ES_PET_SPRITE_WAKE
    ))
        return false;

    /* Touch reaction */

    if (!ES_PetSprite_AddFrame(
        pet,
        ES_PET_ANIM_CLICK,
        ES_PET_SPRITE_REACT
    ))
        return false;

    /* One default idle animation */

    if (!ES_Pet_AddIdleAnimation(pet, &idle_index))
        return false;

    uint32_t idle_pixels[ES_PET_SPRITE_PIXELS];

    ES_PetSprite_Build(
        idle_pixels,
        ES_PET_SPRITE_IDLE
    );

    if (!ES_Pet_AddIdleAnimationFrame(
        pet,
        idle_index,
        idle_pixels
    ))
        return false;

    /* Animation speeds */

    pet->animations[ES_PET_ANIM_STAND].fps = 2;
    pet->animations[ES_PET_ANIM_WALK].fps = 8;
    pet->animations[ES_PET_ANIM_SLEEP].fps = 2;
    pet->animations[ES_PET_ANIM_WAKEUP].fps = 5;
    pet->animations[ES_PET_ANIM_CLICK].fps = 8;

    pet->idle_animations[idle_index].fps = 2;

    return true;
}

#endif
