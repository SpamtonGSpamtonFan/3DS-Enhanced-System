
#include "pet.h"

#include <stdlib.h>

/*
 * 3DS Enhanced System (3DS-ES)
 * Pet Runtime
 *
 * Target: Nintendo 3DS family
 */

/* Generate a random duration in seconds. */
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

/* Get the currently active animation. */
static ES_PetAnimation *get_current_animation(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet = runtime->active_pet;

    if (runtime->current_animation == ES_PET_ANIM_IDLE)
    {
        if (runtime->selected_idle_animation >=
            ES_PET_MAX_IDLE_ANIMATIONS)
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

/* Reset the current animation. */
static void set_animation(
    ES_PetRuntime *runtime,
    ES_PetAnimationType animation
)
{
    runtime->current_animation = animation;
    runtime->current_frame = 0;
    runtime->animation_timer = 0.0f;
    runtime->animation_finished = false;
}

/* Advance animation frames according to FPS. */
static void update_animation(
    ES_PetRuntime *runtime,
    float delta_seconds
)
{
    ES_PetAnimation *animation;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    animation = get_current_animation(runtime);

    if (animation == NULL ||
        !animation->enabled ||
        animation->frames == NULL ||
        animation->frame_count == 0 ||
        animation->fps == 0)
        return;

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

/* Return to normal standing. */
static void start_standing(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet = runtime->active_pet;

    runtime->state = ES_PET_STATE_STANDING;

    runtime->state_timer = (float)random_duration(
        pet->movement.min_stand_seconds,
        pet->movement.max_stand_seconds
    );

    set_animation(runtime, ES_PET_ANIM_STAND);
}

/* Start walking. */
static void start_walking(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet = runtime->active_pet;

    if (!pet->can_walk)
    {
        start_standing(runtime);
        return;
    }

    runtime->state = ES_PET_STATE_WALKING;

    runtime->state_timer = (float)random_duration(
        pet->movement.min_walk_seconds,
        pet->movement.max_walk_seconds
    );

    set_animation(runtime, ES_PET_ANIM_WALK);
}

/* Start a randomly selected idle animation. */
static void start_idle(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet = runtime->active_pet;

    size_t idle_count = pet->idle_animation_count;

    if (!pet->can_idle ||
        !pet->movement.random_idle_enabled ||
        idle_count == 0)
    {
        start_standing(runtime);
        return;
    }

    if (idle_count > ES_PET_MAX_IDLE_ANIMATIONS)
        idle_count = ES_PET_MAX_IDLE_ANIMATIONS;

    runtime->selected_idle_animation =
        (size_t)(rand() % idle_count);

    runtime->state = ES_PET_STATE_IDLE;

    runtime->state_timer = 3.0f +
        (float)(rand() % 4);

    set_animation(runtime, ES_PET_ANIM_IDLE);
}

/* Start the wakeup animation. */
static void start_waking_up(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet = runtime->active_pet;

    ES_PetAnimation *animation =
        &pet->animations[ES_PET_ANIM_WAKEUP];

    runtime->state = ES_PET_STATE_WAKING_UP;

    set_animation(runtime, ES_PET_ANIM_WAKEUP);

    if (animation->enabled &&
        animation->frame_count > 0 &&
        animation->fps > 0)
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

/* Initialize the pet runtime. */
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

    start_standing(runtime);
}

/* Update pet behavior and animation. */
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

    maximum_x = screen_width - (float)pet->width;

    if (maximum_x < 0.0f)
        maximum_x = 0.0f;

    /* Update the current animation. */
    update_animation(runtime, delta_seconds);

    /* Track inactivity. */
    runtime->inactivity_timer += delta_seconds;

    runtime->inactivity_seconds =
        (uint32_t)runtime->inactivity_timer;

    /* Check whether the pet should fall asleep. */
    if (pet->can_sleep &&
        pet->movement.sleep_after_seconds > 0 &&
        runtime->inactivity_timer >=
            (float)pet->movement.sleep_after_seconds)
    {
        if (runtime->state != ES_PET_STATE_SLEEPING &&
            runtime->state != ES_PET_STATE_WAKING_UP)
        {
            runtime->state = ES_PET_STATE_SLEEPING;

            set_animation(runtime, ES_PET_ANIM_SLEEP);
        }

        return;
    }

    /* Sleeping pets stay asleep until touched. */
    if (runtime->state == ES_PET_STATE_SLEEPING)
        return;

    /* Handle the wakeup animation. */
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

    /* Handle the touch reaction. */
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

    /* Handle walking. */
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

            start_standing(runtime);
            return;
        }

        if (runtime->position_x <= 0.0f)
        {
            runtime->position_x = 0.0f;
            runtime->moving_right = true;

            start_standing(runtime);
            return;
        }

        runtime->state_timer -= delta_seconds;

        if (runtime->state_timer <= 0.0f)
            start_standing(runtime);

        return;
    }

    /* Handle idle animations. */
    if (runtime->state == ES_PET_STATE_IDLE)
    {
        runtime->state_timer -= delta_seconds;

        if (runtime->state_timer <= 0.0f)
            start_standing(runtime);

        return;
    }

    /* Handle normal standing. */
    if (runtime->state == ES_PET_STATE_STANDING)
    {
        runtime->state_timer -= delta_seconds;

        if (runtime->state_timer > 0.0f)
            return;

        /* Randomly choose the next behavior. */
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

/* Called when the user touches the pet. */
void ES_PetRuntime_Touch(
    ES_PetRuntime *runtime
)
{
    ES_Pet *pet;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    pet = runtime->active_pet;

    /* Reset inactivity. */
    runtime->inactivity_timer = 0.0f;
    runtime->inactivity_seconds = 0;

    /* Wake up sleeping pets. */
    if (runtime->state == ES_PET_STATE_SLEEPING)
    {
        start_waking_up(runtime);
        return;
    }

    /* Start the touch reaction. */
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
