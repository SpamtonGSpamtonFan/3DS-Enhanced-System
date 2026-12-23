
#ifndef THREE_DS_ES_FEATURES_H
#define THREE_DS_ES_FEATURES_H

#include <stdbool.h>
#include <stddef.h>

/*
 * 3DS Enhanced System (3DS-ES)
 * Feature Management
 *
 * Target: Nintendo 3DS Family
 * Version: 0.8.2
 */

/* =========================================================
   GENERAL MENU LIMITS
   ========================================================= */

#define ES_SUBMENU_ITEM_COUNT 4

#define ES_PET_CREATOR_SECTION_COUNT 3
#define ES_PET_CREATOR_ANIMATION_COUNT 6
#define ES_PET_MAX_IDLE_ANIMATIONS 5
#define ES_PET_WALKING_TYPE_COUNT 3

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
    FEATURE_COUNT
} ES_FeatureID;

/*
 * Compatibility alias for existing code that still uses
 * FEATURE_PET_CREATOR.
 */
#define FEATURE_PET_CREATOR FEATURE_PETS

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
   PET CREATOR STRUCTURE
   ========================================================= */

typedef enum
{
    ES_PET_CREATOR_ANIMATIONS = 0,
    ES_PET_CREATOR_SETTINGS,
    ES_PET_CREATOR_SAVE
} ES_PetCreatorSectionID;

typedef enum
{
    ES_PET_CREATOR_ANIM_SLEEP = 0,
    ES_PET_CREATOR_ANIM_WALK,
    ES_PET_CREATOR_ANIM_STAND,
    ES_PET_CREATOR_ANIM_CLICKED,
    ES_PET_CREATOR_ANIM_WAKEUP,
    ES_PET_CREATOR_ANIM_IDLE
} ES_PetCreatorAnimationID;

typedef enum
{
    ES_PET_WALK_GROUND = 0,
    ES_PET_WALK_CEILING,
    ES_PET_WALK_HANGING
} ES_PetWalkingType;

/* =========================================================
   HOME MENU
   ========================================================= */

static const ES_SubmenuItem es_home_menu[] =
{
    {
        "Folder Management",
        "Manage HOME Menu folders.",
        "Planned", 0, false
    },
    {
        "Icon Limits",
        "Explore expanded icon limits.",
        "Planned", 0, false
    },
    {
        "Compatibility",
        "Check HOME Menu compatibility.",
        "Planned", 0, false
    }
};

/* =========================================================
   BADGE MANAGER
   ========================================================= */

static const ES_SubmenuItem es_badge_manager[] =
{
    {
        "Browse Badges",
        "Browse installed badge collections.",
        "Planned", 0, false
    },
    {
        "Collection Storage",
        "Manage badge collection capacity.",
        "Planned", 0, false
    },
    {
        "Badge Placement",
        "Manage badge placement.",
        "Planned", 0, false
    }
};

/* =========================================================
   SYSTEM SETTINGS
   ========================================================= */

static const ES_SubmenuItem es_system_settings[] =
{
    {
        "Storage Information",
        "View storage sizes and information.",
        "Planned", 0, false
    },
    {
        "Proxy Profiles",
        "Manage saved proxy profiles.",
        "Planned", 0, false
    },
    {
        "Network Settings",
        "View network configuration.",
        "Planned", 0, false
    }
};

/* =========================================================
   SCREEN STREAMING
   ========================================================= */

static const ES_SubmenuItem es_screen_streaming[] =
{
    {
        "Connection Setup",
        "Prepare a wireless connection.",
        "Planned", 0, false
    },
    {
        "QR Code",
        "Prepare mobile connection pairing.",
        "Planned", 0, false
    },
    {
        "Receiver Information",
        "View streaming requirements.",
        "Planned", 0, false
    }
};

/* =========================================================
   DISCORD
   ========================================================= */

static const ES_SubmenuItem es_discord[] =
{
    {
        "Link Account",
        "Prepare secure account linking.",
        "Planned", 0, false
    },
    {
        "Connection Status",
        "View account connection status.",
        "Planned", 0, false
    },
    {
        "Privacy Information",
        "Learn about secure account access.",
        "Planned", 0, false
    }
};

/* =========================================================
   SYSTEM UPDATES
   ========================================================= */

static const ES_SubmenuItem es_system_updates[] =
{
    {
        "Check for Updates",
        "Check for available releases.",
        "Planned", 0, false
    },
    {
        "Release Information",
        "View version and release details.",
        "Planned", 0, false
    },
    {
        "Update Safety",
        "View update verification information.",
        "Planned", 0, false
    }
};

/* =========================================================
   PETS: MAIN MENU
   ========================================================= */

static const ES_SubmenuItem es_pets[] =
{
    {
        "Pet Creator",
        "Create pets, edit sprites and configure animations.",
        "In Development", 20, false
    },
    {
        "Pet Library",
        "Select and delete saved pets.",
        "In Development", 20, false
    }
};

/* =========================================================
   PET CREATOR: SECTIONS
   ========================================================= */

static const ES_SubmenuItem es_pet_creator_sections[] =
{
    {
        "Animations",
        "Create and edit pet animations.",
        "In Development", 20, false
    },
    {
        "Pet Settings",
        "Configure sleep timing and walking behavior.",
        "In Development", 20, false
    },
    {
        "Save Pet",
        "Save the current pet to the Pet Library.",
        "Planned", 0, false
    }
};

/* =========================================================
   PET CREATOR: ANIMATIONS
   ========================================================= */

static const ES_SubmenuItem es_pet_creator_animations[] =
{
    {
        "Sleep Animation",
        "Edit the animation used while sleeping.",
        "In Development", 20, false
    },
    {
        "Walk Animation",
        "Edit the walking animation.",
        "In Development", 20, false
    },
    {
        "Stand Animation",
        "Edit the standing animation.",
        "In Development", 20, false
    },
    {
        "Clicked On Animation",
        "Edit the reaction when the pet is touched.",
        "Planned", 0, false
    },
    {
        "Wakeup Animation",
        "Edit the animation used when waking up.",
        "Planned", 0, false
    },
    {
        "Idle Animations",
        "Store and edit up to five idle animations.",
        "Planned", 0, false
    }
};

/* =========================================================
   PET CREATOR: PET SETTINGS
   ========================================================= */

static const ES_SubmenuItem es_pet_creator_settings[] =
{
    {
        "Time Before Falling Asleep",
        "Set how long the pet waits before sleeping.",
        "Planned", 0, false
    },
    {
        "Walking Type",
        "Choose where and how the pet moves.",
        "Planned", 0, false
    }
};

/* =========================================================
   PET CREATOR: WALKING TYPES
   ========================================================= */

static const ES_SubmenuItem es_pet_walking_types[] =
{
    {
        "Ground",
        "Walk along the bottom screen edge.",
        "Planned", 0, false
    },
    {
        "Ceiling",
        "Walk along the upper screen edge.",
        "Planned", 0, false
    },
    {
        "Hanging",
        "Hang upside down from the upper screen edge.",
        "Planned", 0, false
    }
};

/* =========================================================
   SPRITE EDITOR: TRANSFORMATION TOOLS
   ========================================================= */

typedef enum
{
    ES_PET_TRANSFORM_NONE = 0,
    ES_PET_TRANSFORM_ROTATE_90_CW,
    ES_PET_TRANSFORM_ROTATE_90_CCW,
    ES_PET_TRANSFORM_ROTATE_180,
    ES_PET_TRANSFORM_FLIP_HORIZONTAL,
    ES_PET_TRANSFORM_FLIP_VERTICAL
} ES_PetSpriteTransform;

/* =========================================================
   PRESENTS
   ========================================================= */

static const ES_SubmenuItem es_presents[] =
{
    {
        "Wrap a Game",
        "Turn an existing game into a gift presentation.",
        "Planned", 0, false
    },
    {
        "Gift Clone",
        "Create a metadata-based gift representation.",
        "Planned", 0, false
    },
    {
        "Create Indestructible Gift",
        "Create and manage recursive gift presentations.",
        "Planned", 0, false
    }
};

/* =========================================================
   MAIN FEATURE DEFINITIONS
   ========================================================= */

static const ES_Feature es_features[FEATURE_COUNT] =
{
    {
        FEATURE_HOME_MENU,
        "HOME Menu",
        "Icons, folders and expanded limits.",
        "Planned",
        0,
        false
    },
    {
        FEATURE_BADGE_MANAGER,
        "Badge Manager",
        "Manage badges and larger collections.",
        "Planned",
        0,
        false
    },
    {
        FEATURE_SYSTEM_SETTINGS,
        "System Settings",
        "Storage information and proxy profiles.",
        "Planned",
        0,
        false
    },
    {
        FEATURE_SCREEN_STREAMING,
        "Screen Streaming",
        "Wireless screen streaming to other devices.",
        "Planned",
        0,
        false
    },
    {
        FEATURE_DISCORD,
        "Discord",
        "Secure account connection using OAuth.",
        "Planned",
        0,
        false
    },
    {
        FEATURE_SYSTEM_UPDATES,
        "System Updates",
        "Verified over-the-air updates.",
        "Planned",
        0,
        false
    },
    {
        FEATURE_PETS,
        "Pets",
        "Create, customize and manage pixel pets.",
        "In Progress",
        20,
        false
    },
    {
        FEATURE_PRESENTS,
        "Presents",
        "Create, wrap and manage digital gifts.",
        "Planned",
        0,
        false
    }
};

/* =========================================================
   MAIN SUBMENU LOOKUP
   ========================================================= */

static const ES_SubmenuItem *const es_submenus[FEATURE_COUNT] =
{
    es_home_menu,
    es_badge_manager,
    es_system_settings,
    es_screen_streaming,
    es_discord,
    es_system_updates,
    es_pets,
    es_presents
};

static const int es_submenu_counts[FEATURE_COUNT] =
{
    3,
    3,
    3,
    3,
    3,
    3,
    2,
    3
};

/* =========================================================
   PET CREATOR LOOKUP
   ========================================================= */

static inline int es_pet_creator_section_count(void)
{
    return ES_PET_CREATOR_SECTION_COUNT;
}

static inline const ES_SubmenuItem *es_pet_creator_section_get(
    int section_id
)
{
    if (
        section_id < 0 ||
        section_id >= ES_PET_CREATOR_SECTION_COUNT
    )
        return NULL;

    return &es_pet_creator_sections[section_id];
}

static inline int es_pet_creator_animation_count(void)
{
    return ES_PET_CREATOR_ANIMATION_COUNT;
}

static inline const ES_SubmenuItem *es_pet_creator_animation_get(
    int animation_id
)
{
    if (
        animation_id < 0 ||
        animation_id >= ES_PET_CREATOR_ANIMATION_COUNT
    )
        return NULL;

    return &es_pet_creator_animations[animation_id];
}

static inline int es_pet_creator_settings_count(void)
{
    return (int)(
        sizeof(es_pet_creator_settings) /
        sizeof(es_pet_creator_settings[0])
    );
}

static inline const ES_SubmenuItem *es_pet_creator_setting_get(
    int setting_id
)
{
    if (
        setting_id < 0 ||
        setting_id >= es_pet_creator_settings_count()
    )
        return NULL;

    return &es_pet_creator_settings[setting_id];
}

static inline int es_pet_walking_type_count(void)
{
    return ES_PET_WALKING_TYPE_COUNT;
}

static inline const ES_SubmenuItem *es_pet_walking_type_get(
    int walking_type_id
)
{
    if (
        walking_type_id < 0 ||
        walking_type_id >= ES_PET_WALKING_TYPE_COUNT
    )
        return NULL;

    return &es_pet_walking_types[walking_type_id];
}

/* =========================================================
   FEATURE VALIDATION
   ========================================================= */

static inline bool es_feature_is_valid(int id)
{
    return id >= 0 && id < FEATURE_COUNT;
}

/* =========================================================
   GET FEATURE
   ========================================================= */

static inline const ES_Feature *es_feature_get(int id)
{
    if (!es_feature_is_valid(id))
        return NULL;

    return &es_features[id];
}

/* =========================================================
   MAIN SUBMENU COUNT
   ========================================================= */

static inline int es_submenu_count(int feature_id)
{
    if (!es_feature_is_valid(feature_id))
        return 0;

    return es_submenu_counts[feature_id];
}

/* =========================================================
   GET MAIN SUBMENU ITEM
   ========================================================= */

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
   GET SUBMENU PROGRESS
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

/* =========================================================
   GET FEATURE PROGRESS
   ========================================================= */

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
        total += es_submenu_get_progress(feature_id, i);
    }

    return total / count;
}

#endif
