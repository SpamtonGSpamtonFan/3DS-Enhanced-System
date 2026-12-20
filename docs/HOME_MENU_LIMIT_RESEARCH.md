
# HOME Menu Limit Research

Project: 3DS Enhanced System (3DS-ES)
Target: Original Nintendo 2DS
Region: Europe (EUR)
System version: 11.17.0-50E
Custom firmware: Luma3DS 13.5

## 1. Project Goal

The main goal of 3DS-ES is to improve the Nintendo 3DS HOME Menu
icon limit.

The desired behavior is:

- A folder should occupy only one slot in the HOME Menu limit.
- Games and applications stored inside that folder should not
  consume additional root-level slots.
- A large number of applications should remain accessible.
- Existing HOME Menu folders, badges, themes and homebrew
  applications should remain compatible whenever possible.

This behavior must be implemented in the actual HOME Menu,
not simulated by a separate application.

## 2. Known Information

The commonly documented HOME Menu limit is 300 icons.

The Luma3DS project has an issue discussing this limitation:

https://github.com/LumaTeam/Luma3DS/issues/103

The discussion identifies the limit as an icon limit rather
than simply a limit on installed titles.

Folders and placed badges are also relevant to the icon limit.

Nintendo's documentation describes the normal folder system:
- Up to 60 folders.
- Up to 60 software icons per folder.

Reference:
https://www.nintendo.com/eu/media/downloads/support_1/nintendo_3ds_14/Nintendo3DSXL_OperationsManual_UK.pdf

## 3. Target System

The target device is an original Nintendo 2DS.

Relevant configuration:

- Region: EUR
- HOME Menu Program ID: 0004003000009802
- Luma3DS version: 13.5
- System version: 11.17.0-50E

Luma3DS already recognizes the European HOME Menu.

Relevant source file:

https://github.com/LumaTeam/Luma3DS/blob/master/sysmodules/loader/source/patcher.c

## 4. Research Questions

Before implementing a patch, the following questions must
be answered:

1. Where is the 300-icon limit enforced?
2. How does HOME Menu represent folders internally?
3. Are folder contents counted individually or only as
   visible HOME Menu entries?
4. How are badges included in the icon count?
5. Which memory structures depend on the current limit?
6. Can the limit be increased without breaking existing
   HOME Menu functionality?
7. Can folder contents be handled without consuming
   additional root-level slots?

## 5. Technical Requirements

Any implementation must:

- Support the European HOME Menu.
- Be compatible with Luma3DS where technically possible.
- Preserve existing HOME Menu data.
- Avoid modifying the NAND unnecessarily.
- Handle memory limits of the original Nintendo 2DS.
- Include error handling and validation.
- Be reversible.
- Never overwrite original system data without a verified
  backup and an explicit recovery plan.

## 6. Testing Plan

Testing must take place on a separate test SD card.

The user's private 64 GB SD card must remain untouched.

Testing stages:

1. Analyze the original HOME Menu behavior.
2. Identify the relevant counting logic.
3. Develop a reversible experimental patch.
4. Test with a small number of titles.
5. Test folders and badges separately.
6. Test behavior near the original limit.
7. Test compatibility with existing homebrew.
8. Verify recovery and rollback.

No experimental patch may be installed before its behavior
and recovery procedure have been reviewed.

## 7. Current Development Status

Research phase.

No HOME Menu limit patch has been implemented yet.

The current 3DS-ES CIA is a separate homebrew application.
It does not currently modify the HOME Menu or remove its
300-icon limitation.

## 8. Main Development Priority

Priority 1:
Investigate and implement the HOME Menu folder and icon
limit improvement.

Other features of 3DS-ES remain secondary until this
research has produced a technically verified approach.
