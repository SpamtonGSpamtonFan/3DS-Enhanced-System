
# HOME Menu Internal Structure

Project: 3DS Enhanced System (3DS-ES)

Target: Original Nintendo 2DS
Region: Europe (EUR)
System version: 11.17.0-50E
Custom firmware: Luma3DS 13.5

## 1. Research Objective

Investigate the relationship between:

- The documented 360-entry data structures.
- The commonly documented 300-icon HOME Menu limit.
- Folder contents and folder icons.
- The HOME Menu icon cache.

The objective is to determine whether the visible icon
limit can be increased safely.

## 2. Important Data Files

### Launcher.dat

Stores HOME Menu information for NAND titles.

### SaveData.dat

Stores HOME Menu information for SD titles.

### Cache.dat

Stores metadata for cached icons.

### CacheD.dat

Stores cached icon graphics.

## 3. Documented 360-Entry Structures

According to 3dbrew:

Both Launcher.dat and SaveData.dat contain arrays
with 360 title ID entries.

Relevant structures include:

- Title ID arrays.
- Icon position arrays.
- Folder assignment arrays.

The icon cache also has documented capacity for
360 icon entries.

Important:

360 entries in a data structure do not prove that
360 icons can be displayed simultaneously.

The actual runtime restriction still needs to be found.

## 4. Folder Data

The HOME Menu stores folder-related information,
including:

- Folder positions.
- Folder row settings.
- Folder cursor positions.
- Folder names.
- Folder identifiers.
- Folder assignments for individual icons.

The exact relationship between these structures
and the 300-icon restriction requires further analysis.

## 5. Main Technical Questions

1. Why do the data structures contain 360 entries?
2. Where is the 300-icon restriction enforced?
3. Is the restriction checked during startup,
   icon loading, or layout generation?
4. How are folder contents handled internally?
5. Does the icon cache impose an independent restriction?
6. Are there additional memory or rendering limits?
7. Can the restriction be changed without corrupting
   existing HOME Menu data?

## 6. Luma3DS Compatibility

The European HOME Menu has the program ID:

0004003000009802

Luma3DS recognizes this program ID in:

sysmodules/loader/source/patcher.c

Official source:

https://github.com/LumaTeam/Luma3DS/blob/master/sysmodules/loader/source/patcher.c

The existence of HOME Menu patches does not mean
the icon limit has already been patched.

A dedicated implementation would require separate
research and testing.

## 7. Safety Requirements

- Do not modify original HOME Menu files during research.
- Do not modify NAND data unnecessarily.
- Preserve existing HOME Menu data.
- Use the separate 32 GB test SD card.
- Prepare verified backups and recovery procedures.
- Test compatibility with existing homebrew.
- Never install an unverified experimental build.

## 8. Current Status

Research phase.

The 360-entry structures are documented.

The exact location and implementation of the
300-icon restriction remain unknown.

No HOME Menu limit patch has been implemented.

## 9. Primary References

3dbrew - Home Menu:

https://3dbrew.org/wiki/Home_Menu

Luma3DS - patcher.c:

https://github.com/LumaTeam/Luma3DS/blob/master/sysmodules/loader/source/patcher.c

Luma3DS discussion:

https://github.com/LumaTeam/Luma3DS/issues/103

## 10. Next Objective

Investigate the HOME Menu executable and identify
the code responsible for enforcing the visible
icon limit.

Only after identifying the relevant code should
experimental patch development begin.
