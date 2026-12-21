
#include "pet.h"

#include <stdlib.h>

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

/* Return to normal standing. */
static void start_standing(ES_PetRuntime *runtime)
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
static void start_walking(ES_PetRuntime *runtime)
{
    ES_Pet *pet = runtime->active_pet;

    runtime->state = ES_PET_STATE_WALKING;

    runtime->state_timer = (float)random_duration(
        pet->movement.min_walk_seconds,
        pet->movement.max_walk_seconds
    );

    set_animation(runtime, ES_PET_ANIM_WALK);
}

/* Start a randomly selected idle animation. */
static void start_idle(ES_PetRuntime *runtime)
{
    ES_Pet *pet = runtime->active_pet;

    if (!pet->can_idle ||
        !pet->movement.random_idle_enabled ||
        pet->idle_animation_count == 0)
    {
        start_standing(runtime);
        return;
    }

    runtime->selected_idle_animation =
        (size_t)(rand() % pet->idle_animation_count);

    runtime->state = ES_PET_STATE_IDLE;

    /* Temporary duration until animation timing is implemented. */
    runtime->state_timer = 3.0f +
        (float)(rand() % 4);

    set_animation(runtime, ES_PET_ANIM_IDLE);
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
    runtime->moving_right = true;

    runtime->state = ES_PET_STATE_STANDING;

    runtime->current_frame = 0;
    runtime->animation_timer = 0.0f;
    runtime->state_timer = 0.0f;
    runtime->inactivity_timer = 0.0f;
    runtime->inactivity_seconds = 0;

    runtime->selected_idle_animation = 0;
    runtime->animation_finished = false;

    start_standing(runtime);
}

/* Update pet behavior. */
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

    /* Track inactivity. */
    runtime->inactivity_timer += delta_seconds;

    runtime->inactivity_seconds =
        (uint32_t)runtime->inactivity_timer;

    /* Check whether the pet should fall asleep. */
    if (pet->can_sleep &&
        pet->sleep_after_seconds > 0 &&
        runtime->inactivity_timer >=
            (float)pet->sleep_after_seconds)
    {
        if (runtime->state != ES_PET_STATE_SLEEPING)
        {
            runtime->state = ES_PET_STATE_SLEEPING;
            set_animation(runtime, ES_PET_ANIM_SLEEP);
        }

        return;
    }

    /* Sleeping pets stay asleep until touched. */
    if (runtime->state == ES_PET_STATE_SLEEPING)
        return;

    /* Handle the touch reaction. */
    if (runtime->state == ES_PET_STATE_REACTING)
    {
        runtime->state_timer -= delta_seconds;

        if (runtime->state_timer <= 0.0f)
            start_standing(runtime);

        return;
    }

    /* Handle walking. */
    if (runtime->state == ES_PET_STATE_WALKING)
    {
        float direction = runtime->moving_right ? 1.0f : -1.0f;

        runtime->position_x +=
            direction * pet->walk_speed * delta_seconds;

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
void ES_PetRuntime_Touch(ES_PetRuntime *runtime)
{
    ES_Pet *pet;

    if (runtime == NULL || runtime->active_pet == NULL)
        return;

    pet = runtime->active_pet;

    /* Reset inactivity. */
    runtime->inactivity_timer = 0.0f;
    runtime->inactivity_seconds = 0;

    /* Start the touch reaction or wake up. */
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
