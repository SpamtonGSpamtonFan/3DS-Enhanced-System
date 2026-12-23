
#include "pet.h"

#include <stdlib.h>
#include <stdint.h>

/*
 * 3DS Enhanced System (3DS-ES)
 * Pet Runtime
 *
 * Version: 0.8.3
 * Target: Nintendo 3DS family
 */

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

    if (runtime->current_animation >= ES_PET_ANIMATION_COUNT)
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

static void update_walking_orientation(
    ES_PetRuntime *runtime
)
{
    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    runtime->flipped_horizontal = !runtime->moving_right;

    if (runtime->active_pet->walking_type ==
        ES_PET_WALK_HANGING)
    {
        runtime->rotated_180 = true;
    }
    else
    {
        runtime->rotated_180 = false;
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
            runtime->position_y = 0.0f;
            runtime->rotated_180 = false;
            break;

        case ES_PET_WALK_CEILING:
            runtime->position_y = 0.0f;
            runtime->rotated_180 = false;
            break;

        case ES_PET_WALK_HANGING:
            runtime->position_y = 0.0f;
            runtime->rotated_180 = true;
            break;

        default:
            pet->walking_type = ES_PET_WALK_GROUND;
            runtime->position_y = 0.0f;
            runtime->rotated_180 = false;
            break;
    }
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

    {
        size_t attempts;
        size_t selected = 0;
        bool found = false;

        for (attempts = 0; attempts < idle_count; attempts++)
        {
            selected = (size_t)(rand() % idle_count);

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

    if (pet->walking_type < ES_PET_WALK_GROUND ||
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

    /* Sleep after the configured inactivity duration. */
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

    /* Wakeup animation. */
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

    /* Touch reaction. */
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

    /* Walking movement. */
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

    /* Idle animation. */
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

    /* Standing behavior. */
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

    /* Wake sleeping pets. */
    if (runtime->state == ES_PET_STATE_SLEEPING)
    {
        start_waking_up(runtime);
        return;
    }

    /* Touch reaction. */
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
