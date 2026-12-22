#ifndef THREE_DS_ES_FEATURES_H
#define THREE_DS_ES_FEATURES_H

#include <stdbool.h>
#include <stddef.h>

/*
 * 3DS Enhanced System (3DS-ES)
 * Feature Management
 *
 * Target: Nintendo 3DS Family
 * Version: 0.4.0
 */

typedef enum
{
    FEATURE_HOME_MENU = 0,
    FEATURE_BADGE_MANAGER,
    FEATURE_SYSTEM_SETTINGS,
    FEATURE_SCREEN_STREAMING,
    FEATURE_DISCORD,
    FEATURE_SYSTEM_UPDATES,
    FEATURE_PET_CREATOR,
    FEATURE_PRESENTS,
    FEATURE_COUNT
} ES_FeatureID;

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
   HOME MENU
   ========================================================= */

static const ES_SubmenuItem es_home_menu[] =
{
    {
        "Folder Management",
        "Manage HOME Menu folders.",
        "Planned",
        0,
        false
    },
    {
        "Icon Limits",
        "Explore expanded icon limits.",
        "Planned",
        0,
        false
    },
    {
        "Compatibility",
        "Check HOME Menu compatibility.",
        "Planned",
        0,
        false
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
        "Planned",
        0,
        false
    },
    {
        "Collection Storage",
        "Manage badge collection capacity.",
        "Planned",
        0,
        false
    },
    {
        "Badge Placement",
        "Manage badge placement.",
        "Planned",
        0,
        false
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
        "Planned",
        0,
        false
    },
    {
        "Proxy Profiles",
        "Manage saved proxy profiles.",
        "Planned",
        0,
        false
    },
    {
        "Network Settings",
        "View network configuration.",
        "Planned",
        0,
        false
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
        "Planned",
        0,
        false
    },
    {
        "QR Code",
        "Prepare mobile connection pairing.",
        "Planned",
        0,
        false
    },
    {
        "Receiver Information",
        "View streaming requirements.",
        "Planned",
        0,
        false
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
        "Planned",
        0,
        false
    },
    {
        "Connection Status",
        "View account connection status.",
        "Planned",
        0,
        false
    },
    {
        "Privacy Information",
        "Learn about secure account access.",
        "Planned",
        0,
        false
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
        "Planned",
        0,
        false
    },
    {
        "Release Information",
        "View version and release details.",
        "Planned",
        0,
        false
    },
    {
        "Update Safety",
        "View update verification information.",
        "Planned",
        0,
        false
    }
};

/* =========================================================
   PET CREATOR
   ========================================================= */

static const ES_SubmenuItem es_pet_creator[] =
{
    {
        "Pet Library",
        "Create, rename and manage saved pets.",
        "In Development",
        20,
        false
    },
    {
        "Sprite Editor",
        "Draw sprites and choose colors.",
        "In Development",
        20,
        false
    },
    {
        "Animation & Behavior",
        "Animations, idle behavior and ceiling hanging.",
        "In Development",
        20,
        false
    },
    {
        "Ceiling Movement",
        "Automatic attachment detection and ceiling movement.",
        "Planned",
        0,
        false
    }
};

/* =========================================================
   PRESENTS
   ========================================================= */

static const ES_SubmenuItem es_presents[] =
{
    {
        "Wrap a Game",
        "Turn an existing game into a gift presentation.",
        "Planned",
        0,
        false
    },
    {
        "Gift Clone",
        "Create a metadata-based gift representation.",
        "Planned",
        0,
        false
    },
    {
        "Create Indestructible Gift",
        "Create and manage recursive gift presentations.",
        "Planned",
        0,
        false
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
        FEATURE_PET_CREATOR,
        "Pet Creator",
        "Create, animate and manage pixel pets.",
        "In Progress",
        15,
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
   SUBMENU LOOKUP
   ========================================================= */

static const ES_SubmenuItem *const es_submenus[FEATURE_COUNT] =
{
    es_home_menu,
    es_badge_manager,
    es_system_settings,
    es_screen_streaming,
    es_discord,
    es_system_updates,
    es_pet_creator,
    es_presents
};

static const int es_submenu_counts[FEATURE_COUNT] =
{
    3, /* HOME Menu */
    3, /* Badge Manager */
    3, /* System Settings */
    3, /* Screen Streaming */
    3, /* Discord */
    3, /* System Updates */
    4, /* Pet Creator */
    3  /* Presents */
};

/* =========================================================
   VALIDATION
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
   GET SUBMENU COUNT
   ========================================================= */

static inline int es_submenu_count(int feature_id)
{
    if (!es_feature_is_valid(feature_id))
        return 0;

    return es_submenu_counts[feature_id];
}

/* =========================================================
   GET SUBMENU ITEM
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
   GET INDIVIDUAL SUBMENU PROGRESS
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
   CALCULATE OVERALL FEATURE PROGRESS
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
        total += es_submenu_get_progress(
            feature_id,
            i
        );
    }

    return total / count;
}

#endif
