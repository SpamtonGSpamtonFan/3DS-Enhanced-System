
#ifndef THREE_DS_ES_FEATURES_H
#define THREE_DS_ES_FEATURES_H

#include <stdbool.h>
#include <stddef.h>

/*
 * 3DS Enhanced System (3DS-ES)
 * Feature Management
 *
 * Target: Nintendo 3DS Family
 * Version: 0.8.4
 */

#define ES_SUBMENU_ITEM_COUNT 4

/* =========================================================
   MAIN FEATURES
   ========================================================= */

typedef enum
{
    FEATURE_HOME_MENU = 0,
    FEATURE_BADGE_MANAGER,
    FEATURE_SYSTEM_SETTINGS,
    FEATURE_SCREEN_STREAMING,
    FEATURE_DISCORD,
    FEATURE_SYSTEM_UPDATES,
    FEATURE_PETS,
    FEATURE_PRESENTS,
    FEATURE_GAME_FORWARDERS,
    FEATURE_POKEMON_SAVE_EDITOR,
    FEATURE_COUNT
} ES_FeatureID;

/* =========================================================
   PET CREATOR SECTIONS
   ========================================================= */

typedef enum
{
    ES_PET_CREATOR_ANIMATIONS = 0,
    ES_PET_CREATOR_SETTINGS,
    ES_PET_CREATOR_SAVE,
    ES_PET_CREATOR_SECTION_COUNT
} ES_PetCreatorSection;

/* =========================================================
   PET ANIMATIONS
   ========================================================= */

typedef enum
{
    ES_PET_CREATOR_SLEEP_ANIMATION = 0,
    ES_PET_CREATOR_WALK_ANIMATION,
    ES_PET_CREATOR_STAND_ANIMATION,
    ES_PET_CREATOR_IDLE_ANIMATIONS,
    ES_PET_CREATOR_WAKEUP_ANIMATION,
    ES_PET_CREATOR_CLICKED_ANIMATION,
    ES_PET_CREATOR_ANIMATION_COUNT
} ES_PetCreatorAnimation;

/* =========================================================
   PET SETTINGS
   ========================================================= */

typedef enum
{
    ES_PET_SETTING_SLEEP_TIME = 0,
    ES_PET_SETTING_WALKING_TYPE,
    ES_PET_CREATOR_SETTING_COUNT
} ES_PetCreatorSetting;

/* =========================================================
   PET WALKING TYPES
   ========================================================= */

typedef enum
{
    ES_PET_WALKING_GROUND = 0,
    ES_PET_WALKING_CEILING,
    ES_PET_WALKING_HANGING,
    ES_PET_CREATOR_WALKING_TYPE_COUNT
} ES_PetCreatorWalkingType;

/* =========================================================
   FEATURE STRUCTURES
   ========================================================= */

typedef struct
{
    ES_FeatureID id;
    const char *name;
    const char *description;
    const char *status;
    int progress;
    bool enabled_by_default;
} ES_Feature;

typedef struct
{
    const char *name;
    const char *description;
    const char *status;
    int progress;
    bool enabled_by_default;
    bool completed;
} ES_SubmenuItem;

/* =========================================================
   SHARED FEATURE DATA
   ========================================================= */

extern ES_Feature es_features[FEATURE_COUNT];

/* =========================================================
   VALIDATION AND LOOKUP
   ========================================================= */

bool es_feature_is_valid(int id);

const ES_Feature *es_feature_get(int id);

int es_submenu_count(int feature_id);

const ES_SubmenuItem *es_submenu_get(
    int feature_id,
    int item_id
);

/* =========================================================
   PROGRESS STATUS
   ========================================================= */

const char *es_progress_get_status(int progress);

/* =========================================================
   FEATURE PROGRESS
   ========================================================= */

int es_submenu_get_progress(
    int feature_id,
    int item_id
);

int es_feature_get_progress(int feature_id);

/* =========================================================
   SUBMENU COMPLETION
   ========================================================= */

bool es_submenu_is_completed(
    int feature_id,
    int item_id
);

bool es_submenu_set_completed(
    int feature_id,
    int item_id,
    bool completed
);

bool es_submenu_toggle_completed(
    int feature_id,
    int item_id
);

/* =========================================================
   SET SUBMENU PROGRESS
   ========================================================= */

bool es_submenu_set_progress(
    int feature_id,
    int item_id,
    int progress
);

/* =========================================================
   REFRESH FEATURE PROGRESS
   ========================================================= */

void es_feature_refresh_all_progress(void);

/* =========================================================
   PET CREATOR COUNTS
   ========================================================= */

int es_pet_creator_section_count(void);

int es_pet_creator_animation_count(void);

int es_pet_creator_settings_count(void);

int es_pet_walking_type_count(void);

/* =========================================================
   PET CREATOR LABELS
   ========================================================= */

const char *es_pet_creator_section_get(int index);

const char *es_pet_creator_animation_get(int index);

const char *es_pet_creator_setting_get(int index);

const char *es_pet_walking_type_get(int index);

#endif
