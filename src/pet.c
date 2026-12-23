
#include "pet.h"

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

/*
 * 3DS Enhanced System (3DS-ES)
 * Pet Creator and Runtime
 *
 * Version: 0.8.3
 * Target: Nintendo 3DS family
 */

#define ES_PET_SCREEN_HEIGHT 240.0f

/* =========================================================
   PET CREATION AND MEMORY MANAGEMENT
   ========================================================= */

bool ES_Pet_Init(
    ES_Pet *pet,
    const char *name,
    uint16_t width,
    uint16_t height
)
{
    size_t i;

    if (pet == NULL || width == 0 || height == 0)
        return false;

    if ((size_t)width >
        SIZE_MAX / (size_t)height / sizeof(uint32_t))
        return false;

    memset(pet, 0, sizeof(ES_Pet));

    if (name != NULL)
    {
        strncpy(
            pet->name,
            name,
            ES_PET_NAME_LENGTH - 1
        );

        pet->name[ES_PET_NAME_LENGTH - 1] = '\0';
    }

    pet->width = width;
    pet->height = height;

    pet->behavior = ES_PET_BEHAVIOR_RANDOM;
    pet->walking_type = ES_PET_WALK_GROUND;

    pet->walk_speed = 30.0f;

    pet->can_walk = true;
    pet->can_idle = true;
    pet->can_sleep = true;
    pet->can_react_to_touch = true;

    pet->movement.min_walk_seconds = 3;
    pet->movement.max_walk_seconds = 8;

    pet->movement.min_stand_seconds = 2;
    pet->movement.max_stand_seconds = 5;

    pet->movement.sleep_after_seconds = 60;

    pet->movement.random_idle_enabled = true;

    for (i = 0; i < ES_PET_ANIMATION_COUNT; i++)
    {
        pet->animations[i].fps = 8;
        pet->animations[i].loop = true;
        pet->animations[i].enabled = false;
    }

    for (i = 0; i < ES_PET_MAX_IDLE_ANIMATIONS; i++)
    {
        pet->idle_animations[i].fps = 8;
        pet->idle_animations[i].loop = true;
        pet->idle_animations[i].enabled = false;
    }

    return true;
}

void ES_Pet_Free(ES_Pet *pet)
{
    size_t i;
    size_t j;

    if (pet == NULL)
        return;

    for (i = 0; i < ES_PET_ANIMATION_COUNT; i++)
    {
        ES_PetAnimation *animation =
            &pet->animations[i];

        if (animation->frames != NULL)
        {
            for (j = 0; j < animation->frame_count; j++)
                free(animation->frames[j].pixels);

            free(animation->frames);
        }
    }

    for (i = 0; i < ES_PET_MAX_IDLE_ANIMATIONS; i++)
    {
        ES_PetAnimation *animation =
            &pet->idle_animations[i];

        if (animation->frames != NULL)
        {
            for (j = 0; j < animation->frame_count; j++)
                free(animation->frames[j].pixels);

            free(animation->frames);
        }
    }

    memset(pet, 0, sizeof(ES_Pet));
}

/* =========================================================
   ANIMATION FRAME MANAGEMENT
   ========================================================= */

static bool add_frame_to_animation(
    ES_Pet *pet,
    ES_PetAnimation *animation,
    const uint32_t *pixels
)
{
    ES_PetFrame *new_frames;
    uint32_t *pixel_copy;
    size_t pixel_count;
    size_t new_capacity;

    if (pet == NULL ||
        animation == NULL ||
        pixels == NULL ||
        pet->width == 0 ||
        pet->height == 0)
        return false;

    pixel_count =
        (size_t)pet->width * (size_t)pet->height;

    if (pixel_count > SIZE_MAX / sizeof(uint32_t))
        return false;

    if (animation->frame_count >= SIZE_MAX / sizeof(ES_PetFrame))
        return false;

    pixel_copy = malloc(
        pixel_count * sizeof(uint32_t)
    );

    if (pixel_copy == NULL)
        return false;

    memcpy(
        pixel_copy,
        pixels,
        pixel_count * sizeof(uint32_t)
    );

    if (animation->frame_count >= animation->frame_capacity)
    {
        if (animation->frame_capacity == 0)
        {
            new_capacity = 4;
        }
        else
        {
            if (animation->frame_capacity > SIZE_MAX / 2)
            {
                free(pixel_copy);
                return false;
            }

            new_capacity =
                animation->frame_capacity * 2;
        }

        if (new_capacity > SIZE_MAX / sizeof(ES_PetFrame))
        {
            free(pixel_copy);
            return false;
        }

        new_frames = realloc(
            animation->frames,
            new_capacity * sizeof(ES_PetFrame)
        );

        if (new_frames == NULL)
        {
            free(pixel_copy);
            return false;
        }

        animation->frames = new_frames;
        animation->frame_capacity = new_capacity;
    }

    animation->frames[
        animation->frame_count
    ].pixels = pixel_copy;

    animation->frame_count++;
    animation->enabled = true;

    return true;
}

bool ES_Pet_AddAnimationFrame(
    ES_Pet *pet,
    ES_PetAnimationType animation,
    const uint32_t *pixels
)
{
    if (pet == NULL)
        return false;

    if ((int)animation < 0 ||
        animation >= ES_PET_ANIMATION_COUNT)
        return false;

    if (animation == ES_PET_ANIM_IDLE)
        return false;

    return add_frame_to_animation(
        pet,
        &pet->animations[animation],
        pixels
    );
}

bool ES_Pet_AddIdleAnimation(
    ES_Pet *pet,
    size_t *idle_index
)
{
    size_t index;
    ES_PetAnimation *animation;

    if (pet == NULL)
        return false;

    if (pet->idle_animation_count >=
        ES_PET_MAX_IDLE_ANIMATIONS)
        return false;

    index = pet->idle_animation_count;

    animation = &pet->idle_animations[index];

    memset(animation, 0, sizeof(ES_PetAnimation));

    animation->fps = 8;
    animation->loop = true;
    animation->enabled = false;

    pet->idle_animation_count++;

    if (idle_index != NULL)
        *idle_index = index;

    return true;
}

bool ES_Pet_AddIdleAnimationFrame(
    ES_Pet *pet,
    size_t idle_index,
    const uint32_t *pixels
)
{
    if (pet == NULL)
        return false;

    if (idle_index >= pet->idle_animation_count ||
        idle_index >= ES_PET_MAX_IDLE_ANIMATIONS)
        return false;

    return add_frame_to_animation(
        pet,
        &pet->idle_animations[idle_index],
        pixels
    );
}

/* =========================================================
   RANDOM HELPERS
   ========================================================= */

static uint32_t random_duration(
    uint32_t minimum,
    uint32_t maximum
)
{
    if (maximum <= minimum)
        return minimum;

    return minimum +
        (uint32_t)(rand() % (maximum - minimum + 1));
}

/* =========================================================
   ANIMATION HELPERS
   ========================================================= */

static ES_PetAnimation *get_current_animation(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet;

    if (runtime == NULL || runtime->active_pet == NULL)
        return NULL;

    pet = runtime->active_pet;

    if (runtime->current_animation == ES_PET_ANIM_IDLE)
    {
        if (runtime->selected_idle_animation >=
            ES_PET_MAX_IDLE_ANIMATIONS)
            return NULL;

        if (runtime->selected_idle_animation >=
            pet->idle_animation_count)
            return NULL;

        return &pet->idle_animations[
            runtime->selected_idle_animation
        ];
    }

    if ((int)runtime->current_animation < 0 ||
        runtime->current_animation >= ES_PET_ANIMATION_COUNT)
        return NULL;

    return &pet->animations[
        runtime->current_animation
    ];
}

static bool animation_is_usable(
    ES_PetAnimation *animation
)
{
    return animation != NULL &&
        animation->enabled &&
        animation->frames != NULL &&
        animation->frame_count > 0 &&
        animation->fps > 0;
}

static void set_animation(
    ES_PetRuntime *runtime,
    ES_PetAnimationType animation
)
{
    if (runtime == NULL)
        return;

    runtime->current_animation = animation;
    runtime->current_frame = 0;
    runtime->animation_timer = 0.0f;
    runtime->animation_finished = false;
}

static void update_animation(
    ES_PetRuntime *runtime,
    float delta_seconds
)
{
    ES_PetAnimation *animation;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    animation = get_current_animation(runtime);

    if (!animation_is_usable(animation))
    {
        runtime->current_frame = 0;
        return;
    }

    if (runtime->current_frame >= animation->frame_count)
        runtime->current_frame = 0;

    runtime->animation_timer += delta_seconds;

    {
        float frame_duration =
            1.0f / (float)animation->fps;

        while (runtime->animation_timer >= frame_duration)
        {
            runtime->animation_timer -= frame_duration;

            if (runtime->current_frame + 1 <
                animation->frame_count)
            {
                runtime->current_frame++;
            }
            else if (animation->loop)
            {
                runtime->current_frame = 0;
            }
            else
            {
                runtime->current_frame =
                    animation->frame_count - 1;

                runtime->animation_finished = true;
                runtime->animation_timer = 0.0f;
                break;
            }
        }
    }
}

/* =========================================================
   MOVEMENT HELPERS
   ========================================================= */

static float get_maximum_x(
    ES_Pet *pet,
    float screen_width
)
{
    float maximum_x;

    if (pet == NULL)
        return 0.0f;

    maximum_x = screen_width - (float)pet->width;

    return maximum_x > 0.0f ? maximum_x : 0.0f;
}

/*
 * Ground:
 *   Normal orientation.
 *
 * Ceiling:
 *   Upside down.
 *
 * Hanging:
 *   Normal orientation, hanging from the upper edge.
 *
 * The horizontal flip is adjusted for Ceiling because
 * rotating the sprite by 180 degrees reverses its facing
 * direction.
 */

static void update_walking_orientation(
    ES_PetRuntime *runtime
)
{
    bool upside_down;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    upside_down =
        runtime->active_pet->walking_type ==
        ES_PET_WALK_CEILING;

    runtime->rotated_180 = upside_down;

    if (upside_down)
    {
        runtime->flipped_horizontal =
            runtime->moving_right;
    }
    else
    {
        runtime->flipped_horizontal =
            !runtime->moving_right;
    }
}

static void update_attachment_position(
    ES_PetRuntime *runtime,
    float screen_width
)
{
    ES_Pet *pet;
    float maximum_x;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    pet = runtime->active_pet;
    maximum_x = get_maximum_x(pet, screen_width);

    if (runtime->position_x < 0.0f)
        runtime->position_x = 0.0f;

    if (runtime->position_x > maximum_x)
        runtime->position_x = maximum_x;

    switch (pet->walking_type)
    {
        case ES_PET_WALK_GROUND:
            runtime->position_y =
                ES_PET_SCREEN_HEIGHT - (float)pet->height;
            break;

        case ES_PET_WALK_CEILING:
            runtime->position_y = 0.0f;
            break;

        case ES_PET_WALK_HANGING:
            runtime->position_y = 0.0f;
            break;

        default:
            pet->walking_type = ES_PET_WALK_GROUND;

            runtime->position_y =
                ES_PET_SCREEN_HEIGHT - (float)pet->height;
            break;
    }

    update_walking_orientation(runtime);
}

/* =========================================================
   STATE HELPERS
   ========================================================= */

static void start_standing(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    pet = runtime->active_pet;

    runtime->state = ES_PET_STATE_STANDING;

    runtime->state_timer = (float)random_duration(
        pet->movement.min_stand_seconds,
        pet->movement.max_stand_seconds
    );

    set_animation(runtime, ES_PET_ANIM_STAND);
}

static void start_walking(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    pet = runtime->active_pet;

    if (!pet->can_walk || pet->walk_speed <= 0.0f)
    {
        start_standing(runtime);
        return;
    }

    runtime->state = ES_PET_STATE_WALKING;

    runtime->state_timer = (float)random_duration(
        pet->movement.min_walk_seconds,
        pet->movement.max_walk_seconds
    );

    update_walking_orientation(runtime);

    set_animation(runtime, ES_PET_ANIM_WALK);
}

static void start_idle(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet;
    size_t idle_count;
    size_t selected = 0;
    size_t start_index;
    size_t offset;
    bool found = false;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    pet = runtime->active_pet;

    idle_count = pet->idle_animation_count;

    if (idle_count > ES_PET_MAX_IDLE_ANIMATIONS)
        idle_count = ES_PET_MAX_IDLE_ANIMATIONS;

    if (!pet->can_idle ||
        !pet->movement.random_idle_enabled ||
        idle_count == 0)
    {
        start_standing(runtime);
        return;
    }

    start_index = (size_t)rand() % idle_count;

    for (offset = 0; offset < idle_count; offset++)
    {
        selected = (start_index + offset) % idle_count;

        if (animation_is_usable(
            &pet->idle_animations[selected]))
        {
            found = true;
            break;
        }
    }

    if (!found)
    {
        start_standing(runtime);
        return;
    }

    runtime->selected_idle_animation = selected;
    runtime->state = ES_PET_STATE_IDLE;

    runtime->state_timer = 3.0f +
        (float)(rand() % 4);

    set_animation(runtime, ES_PET_ANIM_IDLE);
}

static void start_sleeping(
    ES_PetRuntime *runtime
)
{
    if (runtime == NULL)
        return;

    runtime->state = ES_PET_STATE_SLEEPING;

    set_animation(runtime, ES_PET_ANIM_SLEEP);
}

static void start_waking_up(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet;
    ES_PetAnimation *animation;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    pet = runtime->active_pet;

    animation = &pet->animations[ES_PET_ANIM_WAKEUP];

    runtime->state = ES_PET_STATE_WAKING_UP;

    set_animation(runtime, ES_PET_ANIM_WAKEUP);

    if (animation_is_usable(animation) && !animation->loop)
    {
        runtime->state_timer =
            (float)animation->frame_count /
            (float)animation->fps;
    }
    else
    {
        runtime->state_timer = 1.0f;
    }
}

/* =========================================================
   INITIALIZATION
   ========================================================= */

void ES_PetRuntime_Init(
    ES_PetRuntime *runtime,
    ES_Pet *pet
)
{
    if (runtime == NULL || pet == NULL)
        return;

    runtime->active_pet = pet;

    runtime->position_x = 0.0f;
    runtime->position_y = 0.0f;

    runtime->moving_right = true;

    runtime->state = ES_PET_STATE_STANDING;

    runtime->current_animation = ES_PET_ANIM_STAND;
    runtime->current_frame = 0;

    runtime->animation_timer = 0.0f;
    runtime->state_timer = 0.0f;
    runtime->inactivity_timer = 0.0f;

    runtime->inactivity_seconds = 0;

    runtime->selected_idle_animation = 0;

    runtime->animation_finished = false;

    runtime->rotated_180 = false;
    runtime->flipped_horizontal = false;
    runtime->flipped_vertical = false;

    if ((int)pet->walking_type < (int)ES_PET_WALK_GROUND ||
        pet->walking_type > ES_PET_WALK_HANGING)
    {
        pet->walking_type = ES_PET_WALK_GROUND;
    }

    if (pet->idle_animation_count >
        ES_PET_MAX_IDLE_ANIMATIONS)
    {
        pet->idle_animation_count =
            ES_PET_MAX_IDLE_ANIMATIONS;
    }

    update_attachment_position(runtime, 320.0f);

    start_standing(runtime);
}

/* =========================================================
   RUNTIME UPDATE
   ========================================================= */

void ES_PetRuntime_Update(
    ES_PetRuntime *runtime,
    float delta_seconds,
    float screen_width
)
{
    ES_Pet *pet;
    float maximum_x;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    if (delta_seconds <= 0.0f)
        return;

    pet = runtime->active_pet;

    maximum_x = get_maximum_x(pet, screen_width);

    if (runtime->position_x < 0.0f)
        runtime->position_x = 0.0f;

    if (runtime->position_x > maximum_x)
        runtime->position_x = maximum_x;

    update_attachment_position(runtime, screen_width);

    update_animation(runtime, delta_seconds);

    runtime->inactivity_timer += delta_seconds;

    runtime->inactivity_seconds =
        (uint32_t)runtime->inactivity_timer;

    if (pet->can_sleep &&
        pet->movement.sleep_after_seconds > 0 &&
        runtime->inactivity_timer >=
            (float)pet->movement.sleep_after_seconds)
    {
        if (runtime->state != ES_PET_STATE_SLEEPING &&
            runtime->state != ES_PET_STATE_WAKING_UP)
        {
            start_sleeping(runtime);
        }
    }

    if (runtime->state == ES_PET_STATE_SLEEPING)
        return;

    if (runtime->state == ES_PET_STATE_WAKING_UP)
    {
        runtime->state_timer -= delta_seconds;

        if (runtime->animation_finished ||
            runtime->state_timer <= 0.0f)
        {
            start_standing(runtime);
        }

        return;
    }

    if (runtime->state == ES_PET_STATE_REACTING)
    {
        runtime->state_timer -= delta_seconds;

        if (runtime->animation_finished ||
            runtime->state_timer <= 0.0f)
        {
            start_standing(runtime);
        }

        return;
    }

    if (runtime->state == ES_PET_STATE_WALKING)
    {
        float direction =
            runtime->moving_right ? 1.0f : -1.0f;

        float speed = pet->walk_speed;

        if (speed < 0.0f)
            speed = 0.0f;

        runtime->position_x +=
            direction * speed * delta_seconds;

        if (runtime->position_x >= maximum_x)
        {
            runtime->position_x = maximum_x;
            runtime->moving_right = false;

            update_walking_orientation(runtime);
            start_standing(runtime);
            return;
        }

        if (runtime->position_x <= 0.0f)
        {
            runtime->position_x = 0.0f;
            runtime->moving_right = true;

            update_walking_orientation(runtime);
            start_standing(runtime);
            return;
        }

        runtime->state_timer -= delta_seconds;

        if (runtime->state_timer <= 0.0f)
            start_standing(runtime);

        return;
    }

    if (runtime->state == ES_PET_STATE_IDLE)
    {
        runtime->state_timer -= delta_seconds;

        if (runtime->state_timer <= 0.0f ||
            runtime->animation_finished)
        {
            start_standing(runtime);
        }

        return;
    }

    if (runtime->state == ES_PET_STATE_STANDING)
    {
        runtime->state_timer -= delta_seconds;

        if (runtime->state_timer > 0.0f)
            return;

        {
            int choice = rand() % 100;

            if (pet->can_walk && choice < 60)
            {
                start_walking(runtime);
            }
            else if (
                pet->can_idle &&
                pet->movement.random_idle_enabled &&
                pet->idle_animation_count > 0
            )
            {
                start_idle(runtime);
            }
            else if (pet->can_walk)
            {
                start_walking(runtime);
            }
            else
            {
                start_standing(runtime);
            }
        }
    }
}

/* =========================================================
   TOUCH INTERACTION
   ========================================================= */

void ES_PetRuntime_Touch(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    pet = runtime->active_pet;

    runtime->inactivity_timer = 0.0f;
    runtime->inactivity_seconds = 0;

    if (runtime->state == ES_PET_STATE_SLEEPING)
    {
        start_waking_up(runtime);
        return;
    }

    if (pet->can_react_to_touch)
    {
        runtime->state = ES_PET_STATE_REACTING;
        runtime->state_timer = 1.0f;

        set_animation(runtime, ES_PET_ANIM_CLICK);
    }
    else
    {
        start_standing(runtime);
    }
}
