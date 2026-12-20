
# HOME Menu Internal Structure

Project: 3DS Enhanced System (3DS-ES)

Target: Original Nintendo 2DS
Region: Europe (EUR)
System version: 11.17.0-50E
Custom firmware: Luma3DS 13.5

## 1. Purpose

This document investigates the internal HOME Menu data
structures relevant to the 300-icon limitation.

The primary objective is to determine whether folders can
be represented as one root-level HOME Menu entry without
increasing the number of visible root-level icons for
every title stored inside them.

## 2. HOME Menu Save Data

According to the 3dbrew documentation, HOME Menu SaveData.dat
contains several relevant structures.

### Title ID Array

Documented location:
- Offset: 0x8
- Size: 0xB40
- Entries: 360
- Entry type: u64

These entries contain title IDs used for icons displayed
on the HOME Menu.

Unused entries are represented by 0xFFFFFFFFFFFFFFFF.

### Icon Position Array

Documented location:
- Offset: 0xD9A
- Size: 0x2D0
- Entries: 360
- Entry type: s16

Each entry corresponds to a title ID entry.

The values represent linear icon positions rather than
independent X/Y coordinates.

### Folder Information

Documented structures include:

- Folder names:
  Offset 0x1560
  60 UTF-16 folder-name entries.

- Folder identifiers:
  Offset 0x1D58
  60 u32 entries.

These structures are important for understanding how
HOME Menu folders are represented.

## 3. Badge Management

The badge management file is called:

BadgeMngFile.dat

Documented file size:

0xD4A8 bytes

Relevant structures include:

### Badge Counts

- Number of badge sets.
- Number of unique badges.
- Number of placed badges.
- Number of total badges.

### Badge Layout Slots

Documented location:
- Offset: 0xB2E8
- Entries: 360
- Entry size: 0x18 bytes

Each entry contains information about a badge and
its position.

The folder field can contain special values:

- 0xF0FF: Folder icon.
- 0xFFFFFFFF: No folder.

This suggests that badge placement and folder information
are connected to the HOME Menu layout system.

## 4. Icon Cache

HOME Menu also uses two important cache files:

- Cache.dat
- CacheD.dat

The documented cache structure suggests capacity for
360 icon entries.

The cache stores information and graphical data for
icons displayed by HOME Menu.

Increasing a title limit without considering the icon cache
could cause problems.

## 5. Important Distinction

The following limits must not be confused:

1. Installed title capacity.
2. HOME Menu visible icon capacity.
3. Folder capacity.
4. Badge collection capacity.
5. Badge placement capacity.
6. Icon cache capacity.

These are separate technical areas.

Changing one limit does not automatically increase the others.

## 6. Main Research Questions

The following questions remain open:

1. Where exactly is the 300-icon restriction enforced?
2. Why do the documented arrays contain 360 entries?
3. Is 360 a storage capacity, an internal maximum, or a
   different implementation detail?
4. Which entries are counted when folders are opened?
5. Does HOME Menu count folder contents separately?
6. Are there additional limits inside the executable?
7. How does the icon cache behave when more titles are shown?
8. Can the relevant limits be increased safely?

## 7. Implementation Requirements

Any future implementation must:

- Preserve existing HOME Menu data.
- Support the European HOME Menu.
- Be compatible with Luma3DS where possible.
- Avoid unnecessary NAND modifications.
- Validate all modified structures.
- Include backup and rollback procedures.
- Be tested on the separate 32 GB test SD card.
- Preserve existing themes, badges and homebrew compatibility.

## 8. Current Status

Research only.

No internal HOME Menu structures have been modified.

No limit patch has been implemented.

The current 3DS-ES CIA remains an independent homebrew
application.

## 9. Primary References

3dbrew - Home Menu:
https://3dbrew.org/wiki/Home_Menu

Luma3DS source code:
https://github.com/LumaTeam/Luma3DS/blob/master/sysmodules/loader/source/patcher.c

Luma3DS discussion about the 300-title limit:
https://github.com/LumaTeam/Luma3DS/issues/103

## 10. Next Development Objective

Analyze the HOME Menu executable and determine which
code paths enforce the visible icon limit.

Do not modify the original HOME Menu executable during
the research phase.
