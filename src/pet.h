
#ifndef ES_PET_H
#define ES_PET_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*
 * 3DS Enhanced System (3DS-ES)
 * Pet Creator System
 *
 * Version: 0.8.3
 * Target: Nintendo 3DS family
 */

#define ES_PET_NAME_LENGTH 32
#define ES_PET_FORMAT_VERSION 2
#define ES_PET_MAX_IDLE_ANIMATIONS 5

/* Animation types available for each pet. */
typedef enum
{
    ES_PET_ANIM_STAND = 0,
    ES_PET_ANIM_WALK,
    ES_PET_ANIM_IDLE,
    ES_PET_ANIM_CLICK,
    ES_PET_ANIM_SLEEP,
    ES_PET_ANIM_WAKEUP,

    ES_PET_ANIMATION_COUNT

} ES_PetAnimationType;

/* Pet movement types. */
typedef enum
{
    ES_PET_WALK_GROUND = 0,
    ES_PET_WALK_CEILING,
    ES_PET_WALK_HANGING

} ES_PetWalkingType;

/* Sprite editor transformation tools. */
typedef enum
{
    ES_PET_TRANSFORM_NONE = 0,
    ES_PET_TRANSFORM_ROTATE_90_CW,
    ES_PET_TRANSFORM_ROTATE_90_CCW,
    ES_PET_TRANSFORM_ROTATE_180,
    ES_PET_TRANSFORM_FLIP_HORIZONTAL,
    ES_PET_TRANSFORM_FLIP_VERTICAL

} ES_PetSpriteTransform;

/* Individual animation frame. */
typedef struct
{
    uint32_t *pixels;

} ES_PetFrame;

/* Animation data. */
typedef struct
{
    ES_PetFrame *frames;

    size_t frame_count;
    size_t frame_capacity;

    uint16_t fps;

    bool loop;
    bool enabled;

} ES_PetAnimation;

/* Pet behavior mode. */
typedef enum
{
    ES_PET_BEHAVIOR_RANDOM = 0

} ES_PetBehavior;

/* Current pet runtime state. */
typedef enum
{
    ES_PET_STATE_STANDING = 0,
    ES_PET_STATE_WALKING,
    ES_PET_STATE_IDLE,
    ES_PET_STATE_SLEEPING,
    ES_PET_STATE_REACTING,
    ES_PET_STATE_WAKING_UP

} ES_PetState;

/* Pet movement and sleep settings. */
typedef struct
{
    uint32_t min_walk_seconds;
    uint32_t max_walk_seconds;

    uint32_t min_stand_seconds;
    uint32_t max_stand_seconds;

    uint32_t sleep_after_seconds;

    bool random_idle_enabled;

} ES_PetMovementSettings;

/* Complete pet configuration. */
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

    ES_PetWalkingType walking_type;

    float walk_speed;

    bool can_walk;
    bool can_idle;
    bool can_sleep;
    bool can_react_to_touch;

    uint16_t ceiling_attachment_x;
    uint16_t ceiling_attachment_y;

    bool ceiling_attachment_valid;

} ES_Pet;

/* Runtime information for the active pet. */
typedef struct
{
    ES_Pet *active_pet;

    float position_x;
    float position_y;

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

    bool rotated_180;
    bool flipped_horizontal;
    bool flipped_vertical;

} ES_PetRuntime;

/* =========================================================
   PET CREATION AND MEMORY MANAGEMENT
   ========================================================= */

/* Initialize a new pet with default settings. */
bool ES_Pet_Init(
    ES_Pet *pet,
    const char *name,
    uint16_t width,
    uint16_t height
);

/* Release all memory allocated by a pet. */
void ES_Pet_Free(
    ES_Pet *pet
);

/* Add a frame to one of the standard animations. */
bool ES_Pet_AddAnimationFrame(
    ES_Pet *pet,
    ES_PetAnimationType animation,
    const uint32_t *pixels
);

/* Create another custom idle animation. */
bool ES_Pet_AddIdleAnimation(
    ES_Pet *pet,
    size_t *idle_index
);

/* Add a frame to a custom idle animation. */
bool ES_Pet_AddIdleAnimationFrame(
    ES_Pet *pet,
    size_t idle_index,
    const uint32_t *pixels
);

/* =========================================================
   PET RUNTIME
   ========================================================= */

/* Initialize pet runtime. */
void ES_PetRuntime_Init(
    ES_PetRuntime *runtime,
    ES_Pet *pet
);

/* Update pet behavior and movement. */
void ES_PetRuntime_Update(
    ES_PetRuntime *runtime,
    float delta_seconds,
    float screen_width
);

/* Handle pet touch interaction. */
void ES_PetRuntime_Touch(
    ES_PetRuntime *runtime
);

#endif
