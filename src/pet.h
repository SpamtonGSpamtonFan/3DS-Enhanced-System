
#ifndef ES_PET_H
#define ES_PET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * 3DS Enhanced System
 * Pet Creator
 *
 * Pet data, animation and behavior definitions.
 */

#define ES_PET_NAME_LENGTH 32
#define ES_PET_FORMAT_VERSION 1

#define ES_PET_MAX_IDLE_ANIMATIONS 8

/* Animation categories. */
typedef enum
{
    ES_PET_ANIM_STAND = 0,
    ES_PET_ANIM_WALK,
    ES_PET_ANIM_IDLE,
    ES_PET_ANIM_CLICK,
    ES_PET_ANIM_SLEEP,

    ES_PET_ANIMATION_COUNT
} ES_PetAnimationType;

/* One animation frame. */
typedef struct
{
    uint32_t *pixels;
} ES_PetFrame;

/* One animation containing multiple frames. */
typedef struct
{
    ES_PetFrame *frames;

    size_t frame_count;
    size_t frame_capacity;

    uint16_t fps;

    bool loop;
    bool enabled;

} ES_PetAnimation;

/* Movement behavior. */
typedef enum
{
    ES_PET_BEHAVIOR_RANDOM = 0
} ES_PetBehavior;

/* Current pet activity. */
typedef enum
{
    ES_PET_STATE_STANDING = 0,
    ES_PET_STATE_WALKING,
    ES_PET_STATE_SLEEPING
} ES_PetState;

/* Settings for random movement. */
typedef struct
{
    uint32_t min_walk_seconds;
    uint32_t max_walk_seconds;

    uint32_t min_stand_seconds;
    uint32_t max_stand_seconds;

    bool random_idle_enabled;

} ES_PetMovementSettings;

/* Complete saved pet. */
typedef struct
{
    char name[ES_PET_NAME_LENGTH];

    /* Freely configurable sprite dimensions. */
    uint16_t width;
    uint16_t height;

    /* Main animations. */
    ES_PetAnimation animations[ES_PET_ANIMATION_COUNT];

    /* Additional randomly selected idle animations. */
    ES_PetAnimation idle_animations[
        ES_PET_MAX_IDLE_ANIMATIONS
    ];

    size_t idle_animation_count;

    /* Movement configuration. */
    ES_PetBehavior behavior;

    ES_PetMovementSettings movement;

    float walk_speed;

    /* Sleep after this many inactive seconds.
       Zero means sleeping is disabled. */
    uint32_t sleep_after_seconds;

    bool can_walk;
    bool can_idle;
    bool can_sleep;
    bool can_react_to_touch;

} ES_Pet;

/* Runtime information for the active pet. */
typedef struct
{
    ES_Pet *active_pet;

    float position_x;

    bool moving_right;

    ES_PetState state;

    ES_PetAnimationType current_animation;

    size_t current_frame;

    /* Animation timing. */
    float animation_timer;

    /* Time remaining in the current movement state. */
    float state_timer;

    /* Time since the last user interaction. */
    uint32_t inactivity_seconds;

    /* Selected random idle animation. */
    size_t selected_idle_animation;

    bool animation_finished;

} ES_PetRuntime;

#endif
