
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
   PET ANIMATION MENU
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
   PET SETTINGS MENU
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
} ES_SubmenuItem;

/* =========================================================
   MAIN FEATURE SUBMENUS
   ========================================================= */

static ES_SubmenuItem es_home_menu[] =
{
    {"Folder Management", "Manage HOME Menu folders.", "Planned", 0, false},
    {"Icon Limits", "Explore expanded icon limits.", "Planned", 0, false},
    {"Compatibility", "Check HOME Menu compatibility.", "Planned", 0, false}
};

static ES_SubmenuItem es_badge_manager[] =
{
    {"Browse Badges", "Browse installed badge collections.", "Planned", 0, false},
    {"Collection Storage", "Manage badge collection capacity.", "Planned", 0, false},
    {"Badge Placement", "Manage badge placement.", "Planned", 0, false}
};

static ES_SubmenuItem es_system_settings[] =
{
    {"Storage Information", "View storage sizes and information.", "Planned", 0, false},
    {"Proxy Profiles", "Manage saved proxy profiles.", "Planned", 0, false},
    {"Network Settings", "View network configuration.", "Planned", 0, false}
};

static ES_SubmenuItem es_screen_streaming[] =
{
    {"Connection Setup", "Prepare a wireless connection.", "Planned", 0, false},
    {"QR Code", "Prepare mobile connection pairing.", "Planned", 0, false},
    {"Receiver Information", "View streaming requirements.", "Planned", 0, false}
};

static ES_SubmenuItem es_discord[] =
{
    {"Link Account", "Prepare secure account linking.", "Planned", 0, false},
    {"Connection Status", "View account connection status.", "Planned", 0, false},
    {"Privacy Information", "Learn about secure account access.", "Planned", 0, false}
};

static ES_SubmenuItem es_system_updates[] =
{
    {"Check for Updates", "Check for available releases.", "Planned", 0, false},
    {"Release Information", "View version and release details.", "Planned", 0, false},
    {"Update Safety", "View update verification information.", "Planned", 0, false}
};

static ES_SubmenuItem es_pets[] =
{
    {
        "Pet Creator",
        "Create pets, edit sprites and configure animations.",
        "In Development",
        15,
        false
    },
    {
        "Pet Library",
        "Select and delete saved pets.",
        "In Development",
        15,
        false
    }
};

static ES_SubmenuItem es_presents[] =
{
    {"Wrap a Game", "Turn an existing game into a gift presentation.", "Planned", 0, false},
    {"Gift Clone", "Create a metadata-based gift representation.", "Planned", 0, false},
    {"Create Indestructible Gift", "Create and manage recursive gift presentations.", "Planned", 0, false}
};

/* =========================================================
   GAME FORWARDERS
   ========================================================= */

static ES_SubmenuItem es_game_forwarders[] =
{
    {
        "NDS Forwarder",
        "Launch Nintendo DS games from the game library.",
        "Planned",
        0,
        false
    },
    {
        "GBA Forwarder",
        "Launch Game Boy Advance games from the game library.",
        "Planned",
        0,
        false
    },
    {
        "GB Forwarder",
        "Launch original Game Boy games from the game library.",
        "Planned",
        0,
        false
    },
    {
        "GBC Forwarder",
        "Launch Game Boy Color games from the game library.",
        "Planned",
        0,
        false
    }
};

/* =========================================================
   PET CREATOR MENU LABELS
   ========================================================= */

static const char *const es_pet_creator_sections[] =
{
    "Animations",
    "Pet Settings",
    "Save Pet"
};

static const char *const es_pet_creator_animations[] =
{
    "Sleep Animation",
    "Walk Animation",
    "Stand Animation",
    "Idle Animations",
    "Wakeup Animation",
    "Clicked On Animation"
};

static const char *const es_pet_creator_settings[] =
{
    "Time Before Falling Asleep",
    "Walking Type"
};

static const char *const es_pet_walking_types[] =
{
    "Ground",
    "Ceiling",
    "Hanging"
};

/* =========================================================
   MAIN FEATURE DEFINITIONS
   ========================================================= */

static ES_Feature es_features[FEATURE_COUNT] =
{
    {
        FEATURE_HOME_MENU,
        "HOME Menu",
        "Icons, folders and expanded limits.",
        "Planned", 0, false
    },
    {
        FEATURE_BADGE_MANAGER,
        "Badge Manager",
        "Manage badges and larger collections.",
        "Planned", 0, false
    },
    {
        FEATURE_SYSTEM_SETTINGS,
        "System Settings",
        "Storage information and proxy profiles.",
        "Planned", 0, false
    },
    {
        FEATURE_SCREEN_STREAMING,
        "Screen Streaming",
        "Wireless screen streaming to other devices.",
        "Planned", 0, false
    },
    {
        FEATURE_DISCORD,
        "Discord",
        "Secure account connection using OAuth.",
        "Planned", 0, false
    },
    {
        FEATURE_SYSTEM_UPDATES,
        "System Updates",
        "Verified over-the-air updates.",
        "Planned", 0, false
    },
    {
        FEATURE_PETS,
        "Pets",
        "Create, customize and manage pixel pets.",
        "In Development", 15, false
    },
    {
        FEATURE_PRESENTS,
        "Presents",
        "Create, wrap and manage digital gifts.",
        "Planned", 0, false
    },
    {
        FEATURE_GAME_FORWARDERS,
        "Game Forwarders",
        "Launch games from supported retro platforms.",
        "Planned", 0, false
    }
};

/* =========================================================
   SUBMENU LOOKUP
   ========================================================= */

static ES_SubmenuItem *const es_submenus[FEATURE_COUNT] =
{
    es_home_menu,
    es_badge_manager,
    es_system_settings,
    es_screen_streaming,
    es_discord,
    es_system_updates,
    es_pets,
    es_presents,
    es_game_forwarders
};

static const int es_submenu_counts[FEATURE_COUNT] =
{
    3, 3, 3, 3, 3, 3, 2, 3, 4
};

/* =========================================================
   VALIDATION AND LOOKUP
   ========================================================= */

static inline bool es_feature_is_valid(int id)
{
    return id >= 0 && id < FEATURE_COUNT;
}

static inline const ES_Feature *es_feature_get(int id)
{
    if (!es_feature_is_valid(id))
        return NULL;

    return &es_features[id];
}

static inline int es_submenu_count(int feature_id)
{
    if (!es_feature_is_valid(feature_id))
        return 0;

    return es_submenu_counts[feature_id];
}

static inline const ES_SubmenuItem *es_submenu_get(
    int feature_id,
    int item_id
)
{
    if (!es_feature_is_valid(feature_id))
        return NULL;

    if (
        item_id < 0 ||
        item_id >= es_submenu_counts[feature_id]
    )
        return NULL;

    return &es_submenus[feature_id][item_id];
}

/* =========================================================
   PROGRESS STATUS
   ========================================================= */

static inline const char *es_progress_get_status(int progress)
{
    if (progress >= 100)
        return "Finished";

    if (progress > 0)
        return "In Development";

    return "Planned";
}

/* =========================================================
   FEATURE PROGRESS
   ========================================================= */

static inline int es_submenu_get_progress(
    int feature_id,
    int item_id
)
{
    const ES_SubmenuItem *item =
        es_submenu_get(feature_id, item_id);

    if (item == NULL)
        return 0;

    if (item->progress < 0)
        return 0;

    if (item->progress > 100)
        return 100;

    return item->progress;
}

static inline int es_feature_get_progress(int feature_id)
{
    if (!es_feature_is_valid(feature_id))
        return 0;

    int total = 0;
    int count = es_submenu_count(feature_id);

    if (count <= 0)
        return 0;

    for (int i = 0; i < count; i++)
    {
        total += es_submenu_get_progress(
            feature_id,
            i
        );
    }

    return total / count;
}

/* =========================================================
   SET SUBMENU PROGRESS
   ========================================================= */

static inline bool es_submenu_set_progress(
    int feature_id,
    int item_id,
    int progress
)
{
    if (!es_feature_is_valid(feature_id))
        return false;

    if (
        item_id < 0 ||
        item_id >= es_submenu_counts[feature_id]
    )
        return false;

    if (progress < 0)
        progress = 0;

    if (progress > 100)
        progress = 100;

    ES_SubmenuItem *item =
        &es_submenus[feature_id][item_id];

    item->progress = progress;
    item->status = es_progress_get_status(progress);

    int feature_progress =
        es_feature_get_progress(feature_id);

    es_features[feature_id].progress =
        feature_progress;

    es_features[feature_id].status =
        es_progress_get_status(feature_progress);

    return true;
}

/* =========================================================
   REFRESH ALL FEATURE PROGRESS
   ========================================================= */

static inline void es_feature_refresh_all_progress(void)
{
    for (int feature = 0; feature < FEATURE_COUNT; feature++)
    {
        int progress =
            es_feature_get_progress(feature);

        es_features[feature].progress = progress;
        es_features[feature].status =
            es_progress_get_status(progress);
    }
}

/* =========================================================
   PET CREATOR COUNTS AND LABELS
   ========================================================= */

static inline int es_pet_creator_section_count(void)
{
    return ES_PET_CREATOR_SECTION_COUNT;
}

static inline int es_pet_creator_animation_count(void)
{
    return ES_PET_CREATOR_ANIMATION_COUNT;
}

static inline int es_pet_creator_settings_count(void)
{
    return ES_PET_CREATOR_SETTING_COUNT;
}

static inline int es_pet_walking_type_count(void)
{
    return ES_PET_CREATOR_WALKING_TYPE_COUNT;
}

static inline const char *es_pet_creator_section_get(int index)
{
    if (index < 0 || index >= ES_PET_CREATOR_SECTION_COUNT)
        return NULL;

    return es_pet_creator_sections[index];
}

static inline const char *es_pet_creator_animation_get(int index)
{
    if (index < 0 || index >= ES_PET_CREATOR_ANIMATION_COUNT)
        return NULL;

    return es_pet_creator_animations[index];
}

static inline const char *es_pet_creator_setting_get(int index)
{
    if (index < 0 || index >= ES_PET_CREATOR_SETTING_COUNT)
        return NULL;

    return es_pet_creator_settings[index];
}

static inline const char *es_pet_walking_type_get(int index)
{
    if (
        index < 0 ||
        index >= ES_PET_CREATOR_WALKING_TYPE_COUNT
    )
        return NULL;

    return es_pet_walking_types[index];
}

#endif
