
#ifndef THREE_DS_ES_FEATURES_H
#define THREE_DS_ES_FEATURES_H

#include <stdbool.h>
#include <stddef.h>

/*
 * 3DS Enhanced System
 * Feature Management
 *
 * Target: Original Nintendo 2DS
 * Version: 0.3.0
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
    int progress;
    bool enabled_by_default;
} ES_Feature;

typedef struct
{
    const char *name;
    const char *description;
    const char *status;

    /* Individual development progress: 0-100 */
    int progress;

    /* Individual activation state */
    bool enabled_by_default;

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

/* Badge Manager */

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

/* System Settings */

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

/* Screen Streaming */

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

/* Discord */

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

/* System Updates */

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

/* Pet Creator */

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
        "Create animations and set pet behavior.",
        "In Development",
        20,
        false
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

/* Get individual submenu progress */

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

/* Calculate overall feature progress */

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
