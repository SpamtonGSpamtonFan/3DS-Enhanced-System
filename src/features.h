
#ifndef THREE_DS_ES_FEATURES_H
#define THREE_DS_ES_FEATURES_H

#include <stdbool.h>
#include <stddef.h>

/*
 * 3DS Enhanced System
 * Feature Management
 *
 * Target: Original Nintendo 2DS
 * Version: 0.2.0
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
    FEATURE_COUNT
} ES_FeatureID;

typedef struct
{
    ES_FeatureID id;
    const char *name;
    const char *description;
    const char *status;

    /* Development progress: 0-100 */
    int progress;

    /* Initial feature activation state */
    bool enabled_by_default;

} ES_Feature;

typedef struct
{
    const char *name;
    const char *description;
    const char *status;
} ES_SubmenuItem;

/* Main feature definitions */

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
        20,
        false
    }
};

/* HOME Menu */

static const ES_SubmenuItem es_home_menu[] =
{
    {
        "Folder Management",
        "Manage HOME Menu folders.",
        "Planned"
    },
    {
        "Icon Limits",
        "Explore expanded icon limits.",
        "Planned"
    },
    {
        "Compatibility",
        "Check HOME Menu compatibility.",
        "Planned"
    }
};

/* Badge Manager */

static const ES_SubmenuItem es_badge_manager[] =
{
    {
        "Browse Badges",
        "Browse installed badge collections.",
        "Planned"
    },
    {
        "Collection Storage",
        "Manage badge collection capacity.",
        "Planned"
    },
    {
        "Badge Placement",
        "Manage badge placement.",
        "Planned"
    }
};

/* System Settings */

static const ES_SubmenuItem es_system_settings[] =
{
    {
        "Storage Information",
        "View storage sizes and information.",
        "Planned"
    },
    {
        "Proxy Profiles",
        "Manage saved proxy profiles.",
        "Planned"
    },
    {
        "Network Settings",
        "View network configuration.",
        "Planned"
    }
};

/* Screen Streaming */

static const ES_SubmenuItem es_screen_streaming[] =
{
    {
        "Connection Setup",
        "Prepare a wireless connection.",
        "Planned"
    },
    {
        "QR Code",
        "Prepare mobile connection pairing.",
        "Planned"
    },
    {
        "Receiver Information",
        "View streaming requirements.",
        "Planned"
    }
};

/* Discord */

static const ES_SubmenuItem es_discord[] =
{
    {
        "Link Account",
        "Prepare secure account linking.",
        "Planned"
    },
    {
        "Connection Status",
        "View account connection status.",
        "Planned"
    },
    {
        "Privacy Information",
        "Learn about secure account access.",
        "Planned"
    }
};

/* System Updates */

static const ES_SubmenuItem es_system_updates[] =
{
    {
        "Check for Updates",
        "Check for available releases.",
        "Planned"
    },
    {
        "Release Information",
        "View version and release details.",
        "Planned"
    },
    {
        "Update Safety",
        "View update verification information.",
        "Planned"
    }
};

/* Pet Creator */

static const ES_SubmenuItem es_pet_creator[] =
{
    {
        "Pet Library",
        "Create, rename and manage saved pets.",
        "In Development"
    },
    {
        "Sprite Editor",
        "Draw sprites and choose colors.",
        "In Development"
    },
    {
        "Animation & Behavior",
        "Create animations and set pet behavior.",
        "In Development"
    }
};

#define ES_SUBMENU_ITEM_COUNT 3

/* Submenu lookup */

static const ES_SubmenuItem *const es_submenus[FEATURE_COUNT] =
{
    es_home_menu,
    es_badge_manager,
    es_system_settings,
    es_screen_streaming,
    es_discord,
    es_system_updates,
    es_pet_creator
};

/* Validation */

static inline bool es_feature_is_valid(int id)
{
    return id >= 0 && id < FEATURE_COUNT;
}

/* Get feature */

static inline const ES_Feature *es_feature_get(int id)
{
    if (!es_feature_is_valid(id))
        return NULL;

    return &es_features[id];
}

/* Get feature progress */

static inline int es_feature_get_progress(int id)
{
    const ES_Feature *feature = es_feature_get(id);

    if (feature == NULL)
        return 0;

    if (feature->progress < 0)
        return 0;

    if (feature->progress > 100)
        return 100;

    return feature->progress;
}

/* Get submenu count */

static inline int es_submenu_count(int feature_id)
{
    if (!es_feature_is_valid(feature_id))
        return 0;

    return ES_SUBMENU_ITEM_COUNT;
}

/* Get submenu item */

static inline const ES_SubmenuItem *es_submenu_get(
    int feature_id,
    int item_id
)
{
    if (!es_feature_is_valid(feature_id))
        return NULL;

    if (item_id < 0 || item_id >= ES_SUBMENU_ITEM_COUNT)
        return NULL;

    return &es_submenus[feature_id][item_id];
}

#endif
