
#include "features.h"

#include <stddef.h>

/* =========================================================
   MAIN FEATURE SUBMENUS
   ========================================================= */

static ES_SubmenuItem es_home_menu[] =
{
    {"Folder Management", "Manage HOME Menu folders.", "Planned", 0, false, false},
    {"Icon Limits", "Explore expanded icon limits.", "Planned", 0, false, false},
    {"Compatibility", "Check HOME Menu compatibility.", "Planned", 0, false, false}
};

static ES_SubmenuItem es_badge_manager[] =
{
    {"Browse Badges", "Browse installed badge collections.", "Planned", 0, false, false},
    {"Collection Storage", "Manage badge collection capacity.", "Planned", 0, false, false},
    {"Badge Placement", "Manage badge placement.", "Planned", 0, false, false}
};

static ES_SubmenuItem es_system_settings[] =
{
    {"Storage Information", "View storage sizes and information.", "Planned", 0, false, false},
    {"Proxy Profiles", "Manage saved proxy profiles.", "Planned", 0, false, false},
    {"Network Settings", "View network configuration.", "Planned", 0, false, false}
};

static ES_SubmenuItem es_screen_streaming[] =
{
    {"Connection Setup", "Prepare a wireless connection.", "Planned", 0, false, false},
    {"QR Code", "Prepare mobile connection pairing.", "Planned", 0, false, false},
    {"Receiver Information", "View streaming requirements.", "Planned", 0, false, false}
};

static ES_SubmenuItem es_discord[] =
{
    {"Link Account", "Prepare secure account linking.", "Planned", 0, false, false},
    {"Connection Status", "View account connection status.", "Planned", 0, false, false},
    {"Privacy Information", "Learn about secure account access.", "Planned", 0, false, false}
};

static ES_SubmenuItem es_system_updates[] =
{
    {"Check for Updates", "Check for available releases.", "Planned", 0, false, false},
    {"Release Information", "View version and release details.", "Planned", 0, false, false},
    {"Update Safety", "View update verification information.", "Planned", 0, false, false}
};

static ES_SubmenuItem es_pets[] =
{
    {
        "Pet Creator",
        "Create pets, edit sprites and configure animations.",
        "Planned",
        0,
        false,
        false
    },
    {
        "Pet Library",
        "Select and delete saved pets.",
        "Planned",
        0,
        false,
        false
    }
};

static ES_SubmenuItem es_presents[] =
{
    {"Wrap a Game", "Turn an existing game into a gift presentation.", "Planned", 0, false, false},
    {"Gift Clone", "Create a metadata-based gift representation.", "Planned", 0, false, false},
    {"Create Indestructible Gift", "Create and manage recursive gift presentations.", "Planned", 0, false, false}
};

static ES_SubmenuItem es_game_forwarders[] =
{
    {
        "NDS Forwarder",
        "Launch Nintendo DS games from the game library.",
        "Planned",
        0,
        false,
        false
    },
    {
        "GBA Forwarder",
        "Launch Game Boy Advance games from the game library.",
        "Planned",
        0,
        false,
        false
    },
    {
        "GB Forwarder",
        "Launch original Game Boy games from the game library.",
        "Planned",
        0,
        false,
        false
    },
    {
        "GBC Forwarder",
        "Launch Game Boy Color games from the game library.",
        "Planned",
        0,
        false,
        false
    }
};

/* =========================================================
   POKEMON SAVE EDITOR SUBMENU
   ========================================================= */

static ES_SubmenuItem es_pokemon_save_editor[] =
{
    {
        "Select Save File",
        "Browse and select a save file from the SD card.",
        "Planned",
        0,
        false,
        false
    },
    {
        "Game Detection",
        "Identify supported Pokemon games and save formats.",
        "Planned",
        0,
        false,
        false
    },
    {
        "Save File Information",
        "Inspect information about the selected save file.",
        "Planned",
        0,
        false,
        false
    },
    {
        "Backup and Export",
        "Create backups and export save files safely.",
        "Planned",
        0,
        false,
        false
    }
};

/* =========================================================
   PET CREATOR LABELS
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

ES_Feature es_features[FEATURE_COUNT] =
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
        "Planned", 0, false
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
    },
    {
        FEATURE_POKEMON_SAVE_EDITOR,
        "Pokemon Save Editor",
        "Browse, inspect and manage supported Pokemon save files.",
        "Planned", 0, false
    }
};

/* =========================================================
   SUBMENU LOOKUP TABLE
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
    es_game_forwarders,
    es_pokemon_save_editor
};

static const int es_submenu_counts[FEATURE_COUNT] =
{
    3,  /* HOME Menu */
    3,  /* Badge Manager */
    3,  /* System Settings */
    3,  /* Screen Streaming */
    3,  /* Discord */
    3,  /* System Updates */
    2,  /* Pets */
    3,  /* Presents */
    4,  /* Game Forwarders */
    4   /* Pokemon Save Editor */
};

/* =========================================================
   VALIDATION AND LOOKUP
   ========================================================= */

bool es_feature_is_valid(int id)
{
    return id >= 0 && id < FEATURE_COUNT;
}

const ES_Feature *es_feature_get(int id)
{
    if (!es_feature_is_valid(id))
        return NULL;

    return &es_features[id];
}

int es_submenu_count(int feature_id)
{
    if (!es_feature_is_valid(feature_id))
        return 0;

    return es_submenu_counts[feature_id];
}

const ES_SubmenuItem *es_submenu_get(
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

const char *es_progress_get_status(int progress)
{
    if (progress >= 100)
        return "Finished";

    if (progress > 0)
        return "In Development";

    return "Planned";
}

/* =========================================================
   SUBMENU COMPLETION
   ========================================================= */

bool es_submenu_is_completed(
    int feature_id,
    int item_id
)
{
    const ES_SubmenuItem *item =
        es_submenu_get(feature_id, item_id);

    if (item == NULL)
        return false;

    return item->completed;
}

bool es_submenu_set_completed(
    int feature_id,
    int item_id,
    bool completed
)
{
    if (!es_feature_is_valid(feature_id))
        return false;

    if (
        item_id < 0 ||
        item_id >= es_submenu_counts[feature_id]
    )
        return false;

    ES_SubmenuItem *item =
        &es_submenus[feature_id][item_id];

    item->completed = completed;
    item->progress = completed ? 100 : 0;
    item->status = es_progress_get_status(item->progress);

    es_feature_refresh_all_progress();

    return true;
}

bool es_submenu_toggle_completed(
    int feature_id,
    int item_id
)
{
    if (!es_feature_is_valid(feature_id))
        return false;

    if (
        item_id < 0 ||
        item_id >= es_submenu_counts[feature_id]
    )
        return false;

    ES_SubmenuItem *item =
        &es_submenus[feature_id][item_id];

    return es_submenu_set_completed(
        feature_id,
        item_id,
        !item->completed
    );
}

/* =========================================================
   PROGRESS CALCULATION
   ========================================================= */

int es_submenu_get_progress(
    int feature_id,
    int item_id
)
{
    const ES_SubmenuItem *item =
        es_submenu_get(feature_id, item_id);

    if (item == NULL)
        return 0;

    return item->completed ? 100 : 0;
}

int es_feature_get_progress(int feature_id)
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

bool es_submenu_set_progress(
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

    return es_submenu_set_completed(
        feature_id,
        item_id,
        progress >= 100
    );
}

/* =========================================================
   REFRESH ALL FEATURE PROGRESS
   ========================================================= */

void es_feature_refresh_all_progress(void)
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
   PET CREATOR COUNTS
   ========================================================= */

int es_pet_creator_section_count(void)
{
    return ES_PET_CREATOR_SECTION_COUNT;
}

int es_pet_creator_animation_count(void)
{
    return ES_PET_CREATOR_ANIMATION_COUNT;
}

int es_pet_creator_settings_count(void)
{
    return ES_PET_CREATOR_SETTING_COUNT;
}

int es_pet_walking_type_count(void)
{
    return ES_PET_CREATOR_WALKING_TYPE_COUNT;
}

/* =========================================================
   PET CREATOR LABELS
   ========================================================= */

const char *es_pet_creator_section_get(int index)
{
    if (
        index < 0 ||
        index >= ES_PET_CREATOR_SECTION_COUNT
    )
        return NULL;

    return es_pet_creator_sections[index];
}

const char *es_pet_creator_animation_get(int index)
{
    if (
        index < 0 ||
        index >= ES_PET_CREATOR_ANIMATION_COUNT
    )
        return NULL;

    return es_pet_creator_animations[index];
}

const char *es_pet_creator_setting_get(int index)
{
    if (
        index < 0 ||
        index >= ES_PET_CREATOR_SETTING_COUNT
    )
        return NULL;

    return es_pet_creator_settings[index];
}

const char *es_pet_walking_type_get(int index)
{
    if (
        index < 0 ||
        index >= ES_PET_CREATOR_WALKING_TYPE_COUNT
    )
        return NULL;

    return es_pet_walking_types[index];
}
