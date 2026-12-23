
#ifndef THREE_DS_ES_CHANGELOG_H
#define THREE_DS_ES_CHANGELOG_H

#include <stddef.h>

/*
 * 3DS Enhanced System (3DS-ES)
 * Changelog Data
 *
 * Contains eleven documented development versions.
 * Target: Nintendo 3DS family
 */

#define ES_CHANGELOG_VERSION_COUNT 11

typedef struct
{
    const char *version;
    const char *date;
    const char *title;
    const char *summary;
    const char *details;
} ES_ChangelogEntry;

static const ES_ChangelogEntry es_changelog[ES_CHANGELOG_VERSION_COUNT] =
{
    {
        "0.1.0",
        "19 December 2026",
        "First Homebrew Build",
        "Initial 3DS-ES application package.",
        "INITIAL BUILD\n"
        "- First documented 3DS-ES homebrew archive.\n"
        "- Included an executable 3DSX application.\n"
        "- No separate source files or release notes were included.\n"
        "\n"
        "TECHNICAL DETAILS\n"
        "- 3DSX application: 124,692 bytes.\n"
        "- Further functionality cannot be reliably reconstructed "
        "from this archive alone."
    },
    {
        "0.2.0",
        "20 December 2026",
        "Development Package",
        "Additional build formats and application metadata.",
        "BUILD PACKAGE\n"
        "- Added a CIA application package.\n"
        "- Included an ELF development file.\n"
        "- Included SMDH metadata and a BNR banner file.\n"
        "\n"
        "TECHNICAL DETAILS\n"
        "- 3DSX: 124,692 bytes.\n"
        "- CIA: 211,392 bytes.\n"
        "- ELF: 839,852 bytes.\n"
        "- SMDH: 14,016 bytes.\n"
        "- BNR: 90,584 bytes.\n"
        "\n"
        "COMPARISON\n"
        "- The 3DSX file is byte-identical to version 0.1.0.\n"
        "- No executable code change could be confirmed."
    },
    {
        "0.3.0",
        "21 December 2026",
        "Menu and Feature Foundation",
        "Main menu, feature sections and pet runtime symbols.",
        "MENU STRUCTURE\n"
        "- Main menu and feature menu labels are present.\n"
        "- Six feature areas are represented:\n"
        "  HOME Menu, Badge Manager, System Settings,\n"
        "  Screen Streaming, Discord and System Updates.\n"
        "- Submenu names and descriptions are included.\n"
        "\n"
        "PET CREATOR FOUNDATION\n"
        "- Pet-related data structures and runtime symbols\n"
        "  are present in the program.\n"
        "- Recognizable operations include initialization,\n"
        "  updating and touch handling.\n"
        "\n"
        "IMPORTANT\n"
        "- The archive does not prove that every planned\n"
        "  feature was fully implemented.\n"
        "- The embedded program version reads 0.1.0."
    },
    {
        "0.4.0",
        "21 December 2026",
        "Extended Menu Navigation",
        "Additional submenu navigation functionality.",
        "NAVIGATION\n"
        "- A dedicated open_selected_submenu function\n"
        "  is present in the program.\n"
        "- Submenu selection is managed in the program structure.\n"
        "- The existing main menu and feature menu are retained.\n"
        "\n"
        "TECHNICAL DETAILS\n"
        "- 3DSX: 158,388 bytes.\n"
        "- CIA: 234,944 bytes.\n"
        "- ELF: 1,367,688 bytes.\n"
        "\n"
        "COMPARISON\n"
        "- The executable is larger than in version 0.3.0.\n"
        "- Additional navigation symbols are present."
    },
    {
        "0.5.0",
        "21 December 2026",
        "Repeated Build Export",
        "Archive identical to the previous documented build.",
        "PACKAGE COMPARISON\n"
        "- The files match those in the version 0.4.0 archive.\n"
        "- The included build files are byte-identical.\n"
        "\n"
        "RESULT\n"
        "- No new program feature or code change could be confirmed.\n"
        "- All included build files are identical to the version 0.4.0 archive.\n"
        "- This entry documents a repeated export rather than a new\n"
        "  functional development version.\n"
        "- No additional functionality was verified."
    },
    {
        "0.6.0",
        "21 December 2026",
        "Feature Activation",
        "Feature enable states and progress information.",
        "FEATURE MANAGEMENT\n"
        "- Feature activation functions are present.\n"
        "- Recognizable functions include:\n"
        "  toggle_selected_feature,\n"
        "  ui_feature_set_enabled and ui_feature_is_enabled.\n"
        "- A feature card drawing function is present.\n"
        "- Feature progress retrieval is represented.\n"
        "\n"
        "USER INTERFACE\n"
        "- The embedded interface displays version v0.2.0.\n"
        "- The description 'Features and development progress'\n"
        "  is present.\n"
        "\n"
        "TECHNICAL DETAILS\n"
        "- 3DSX: 160,916 bytes.\n"
        "- CIA: 236,480 bytes.\n"
        "- ELF: 1,396,604 bytes.\n"
        "\n"
        "NOTE\n"
        "- These symbols do not prove that every underlying\n"
        "  system feature is fully implemented."
    },
    {
        "0.7.0",
        "21 December 2026",
        "Submenu Activation and Progress",
        "Individual submenu states and progress display.",
        "SUBMENU MANAGEMENT\n"
        "- Functions for toggling individual submenu entries\n"
        "  are present.\n"
        "- Recognizable functions include:\n"
        "  toggle_selected_submenu,\n"
        "  ui_submenu_set_enabled and ui_submenu_is_enabled.\n"
        "- Submenu progress retrieval is represented.\n"
        "\n"
        "USER INTERFACE\n"
        "- A progress bar drawing function is present.\n"
        "- A dedicated submenu card drawing function is present.\n"
        "- The embedded interface displays version v0.3.0.\n"
        "\n"
        "TECHNICAL DETAILS\n"
        "- 3DSX: 161,372 bytes.\n"
        "- CIA: 236,992 bytes.\n"
        "- ELF: 1,399,072 bytes.\n"
        "\n"
        "COMPARISON\n"
        "- Additional submenu state and progress symbols\n"
        "  are present compared with version 0.6.0."
    },
    {
        "0.8.0",
        "22 December 2026",
        "Expanded Feature Planning and Development Overview",
        "Introduces Pet Creator and Presents categories and a dynamic development task list.",
        "FEATURE STRUCTURE\n"
        "- Expanded the feature list from six to eight categories.\n"
        "- Added Pet Creator as a dedicated feature category.\n"
        "- Added Presents as a dedicated feature category.\n"
        "- Updated submenu definitions and progress information.\n"
        "\n"
        "PET CREATOR PLANNING\n"
        "- Added Pet Library to the submenu structure.\n"
        "- Added Sprite Editor to the submenu structure.\n"
        "- Added Animation & Behavior to the submenu structure.\n"
        "- Added Ceiling Hanging & Movement to the submenu structure.\n"
        "- Documented automatic detection of the uppermost sprite pixels\n"
        "  as a planned ceiling attachment approach.\n"
        "\n"
        "PRESENTS PLANNING\n"
        "- Added Wrap a Game.\n"
        "- Added Gift Clone.\n"
        "- Added Create Indestructible Gift.\n"
        "- These entries describe planned concepts, not completed\n"
        "  HOME Menu or title-management functionality.\n"
        "\n"
        "DEVELOPMENT OVERVIEW\n"
        "- Reworked the To-do list to use the actual submenu count\n"
        "  of each feature category.\n"
        "- Removed the assumption that every category has four\n"
        "  submenu entries.\n"
        "- Added a fixed total of 33 category and submenu rows\n"
        "  for the current eight-category structure.\n"
        "- Retained category status, individual progress bars\n"
        "  and the overall project progress display.\n"
        "\n"
        "VERIFICATION STATUS\n"
        "- Source changes have been prepared.\n"
        "- A successful build and on-device test are still required.\n"
        "- Planned concepts must not be interpreted as implemented\n"
        "  or verified system functionality."
    },
    {
        "0.8.1",
        "23 December 2026",
        "Pet Animation Preview Improvements",
        "Updated the Pet preview to display actual animation frame data.",
        "PET PREVIEW\n"
        "- Replaced the previous hardcoded test pet preview.\n"
        "- Added rendering of the active pet animation frames.\n"
        "- Added animation selection based on the current pet state.\n"
        "- Added checks for animation availability and frame data.\n"
        "- Added a fallback message when no usable frame is available.\n"
        "\n"
        "TECHNICAL DETAILS\n"
        "- The preview reads pixel data from the pet frame structure.\n"
        "- Transparent pixels are skipped during rendering.\n"
        "- Preview rendering is limited in size to reduce draw calls.\n"
        "\n"
        "VERIFICATION STATUS\n"
        "- Source changes have been prepared.\n"
        "- A successful complete build is still required.\n"
        "- On-device rendering and performance have not yet been verified."
    },
    {
        "0.8.2",
        "23 December 2026",
        "Pet Creator Menu Restructure",
        "Introduces a nested Pet Creator menu with separate animation and settings sections.",
        "PET CREATOR STRUCTURE\n"
        "- Reorganized Pet Creator into three sections:\n"
        "  Animations, Pet Settings and Save Pet.\n"
        "- Added a dedicated animation selection menu.\n"
        "- Added entries for Sleep, Walk, Stand, Idle,\n"
        "  Wakeup and Clicked On animations.\n"
        "- Planned support for up to five separate Idle animations.\n"
        "\n"
        "PET SETTINGS\n"
        "- Added a separate Pet Settings menu.\n"
        "- Added Time Before Falling Asleep.\n"
        "- Added Walking Type with Ground, Ceiling and Hanging options.\n"
        "\n"
        "USER INTERFACE AND NAVIGATION\n"
        "- Added dedicated UI views for the new Pet Creator sections.\n"
        "- Added nested navigation between the pet menus.\n"
        "- Added placeholder views for the Pet Library,\n"
        "  Save Pet, Sprite Editor and sleep settings.\n"
        "\n"
        "IMPLEMENTATION STATUS\n"
        "- Menu structure and navigation have been prepared.\n"
        "- Actual sprite editing and transformation operations\n"
        "  are not yet implemented.\n"
        "- Persistent pet saving, selection and deletion\n"
        "  are not yet implemented.\n"
        "- Walking behavior settings are not yet connected\n"
        "  to the pet runtime.\n"
        "- A successful complete build and on-device test\n"
        "  are still required."
    },
    {
        "0.8.3",
        "23 December 2026",
        "Pet System Integration and Runtime Improvements",
        "Integrates the pet sprite, animation runtime and main menu rendering.",
        "PET SYSTEM\n"
        "- Integrated the pet sprite with the pet runtime.\n"
        "- Added generated pet sprite animation frames.\n"
        "- Connected standing, walking, sleeping, waking up\n"
        "  and click reaction animations.\n"
        "- Added pet movement and runtime updates.\n"
        "- Added pet rendering directly to the main menu.\n"
        "\n"
        "PET CREATOR\n"
        "- Improved the connection between pet animation data\n"
        "  and the preview rendering system.\n"
        "- Added animation lookup and validation checks.\n"
        "- Improved handling of different walking types.\n"
        "\n"
        "BUG FIXES\n"
        "- Resolved a duplicate enum identifier between\n"
        "  the pet system and Pet Creator feature definitions.\n"
        "\n"
        "BUILD AND VERIFICATION\n"
        "- Successfully completed a new project build.\n"
        "- The resulting CIA package is ready for testing.\n"
        "- On-device behavior and rendering still need to be tested\n"
        "  on the original Nintendo 2DS."
    }
};

static inline const ES_ChangelogEntry *es_changelog_get(int index)
{
    if (index < 0 || index >= ES_CHANGELOG_VERSION_COUNT)
        return NULL;

    return &es_changelog[index];
}

static inline int es_changelog_count(void)
{
    return ES_CHANGELOG_VERSION_COUNT;
}

#endif
