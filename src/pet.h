
#ifndef ES_PET_H
#define ES_PET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ES_PET_NAME_LENGTH 32
#define ES_PET_FORMAT_VERSION 1
#define ES_PET_MAX_IDLE_ANIMATIONS 8

typedef enum
{
    ES_PET_ANIM_STAND = 0,
    ES_PET_ANIM_WALK,
    ES_PET_ANIM_IDLE,
    ES_PET_ANIM_CLICK,
    ES_PET_ANIM_SLEEP,

    ES_PET_ANIMATION_COUNT
} ES_PetAnimationType;

typedef struct
{
    uint32_t *pixels;
} ES_PetFrame;

typedef struct
{
    ES_PetFrame *frames;

    size_t frame_count;
    size_t frame_capacity;

    uint16_t fps;

    bool loop;
    bool enabled;

} ES_PetAnimation;

typedef enum
{
    ES_PET_BEHAVIOR_RANDOM = 0
} ES_PetBehavior;

typedef enum
{
    ES_PET_STATE_STANDING = 0,
    ES_PET_STATE_WALKING,
    ES_PET_STATE_IDLE,
    ES_PET_STATE_SLEEPING,
    ES_PET_STATE_REACTING
} ES_PetState;

typedef struct
{
    uint32_t min_walk_seconds;
    uint32_t max_walk_seconds;

    uint32_t min_stand_seconds;
    uint32_t max_stand_seconds;

    bool random_idle_enabled;

} ES_PetMovementSettings;

typedef struct
{
    char name[ES_PET_NAME_LENGTH];

    uint16_t width;
    uint16_t height;

    ES_PetAnimation animations[ES_PET_ANIMATION_COUNT];

    ES_PetAnimation idle_animations[
        ES_PET_MAX_IDLE_ANIMATIONS
    ];

    size_t idle_animation_count;

    ES_PetBehavior behavior;

    ES_PetMovementSettings movement;

    float walk_speed;

    uint32_t sleep_after_seconds;

    bool can_walk;
    bool can_idle;
    bool can_sleep;
    bool can_react_to_touch;

} ES_Pet;

typedef struct
{
    ES_Pet *active_pet;

    float position_x;

    bool moving_right;

    ES_PetState state;

    ES_PetAnimationType current_animation;

    size_t current_frame;

    float animation_timer;
    float state_timer;
    float inactivity_timer;

    uint32_t inactivity_seconds;

    size_t selected_idle_animation;

    bool animation_finished;

} ES_PetRuntime;

/* Pet engine functions. */

void ES_PetRuntime_Init(
    ES_PetRuntime *runtime,
    ES_Pet *pet
);

void ES_PetRuntime_Update(
    ES_PetRuntime *runtime,
    float delta_seconds,
    float screen_width
);

void ES_PetRuntime_Touch(
    ES_PetRuntime *runtime
);

#endif
