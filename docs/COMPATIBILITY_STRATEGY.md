
# 3DS-ES Compatibility Strategy

Project: 3DS Enhanced System
Version: 0.1.0

## 1. Main Objective

3DS-ES must be designed for the entire Nintendo 3DS
family, not only the original Nintendo 2DS.

The long-term goal is compatibility with all supported
hardware models, regions and system software versions.

Compatibility must be verified through testing.
It must never be assumed.

## 2. Supported Hardware Targets

The following consoles are project targets:

- Original Nintendo 3DS
- Nintendo 3DS XL
- Original Nintendo 2DS
- New Nintendo 3DS
- New Nintendo 3DS XL
- New Nintendo 2DS XL

## 3. Region Support

The project should eventually support:

- EUR
- USA
- JPN
- KOR
- CHN
- TWN

Each region may have different HOME Menu program
identifiers and software revisions.

Region-specific implementations must be handled
separately where necessary.

## 4. System Version Support

The long-term goal is support for all relevant
Nintendo 3DS system software versions.

The implementation must not assume that every
system version uses identical HOME Menu code.

Each supported version must have a verified
compatibility profile.

Unknown versions must not receive experimental patches.

## 5. Architecture

3DS-ES should use a modular architecture.

### Core

Shared application logic.

Responsibilities:
- User interface
- Feature management
- Configuration
- Logging
- Error handling

### Hardware Detection

Responsibilities:
- Detect console model.
- Detect available hardware capabilities.
- Detect memory constraints.
- Select appropriate implementation.

### System Detection

Responsibilities:
- Detect system version.
- Detect HOME Menu title.
- Detect region.
- Identify the HOME Menu revision.

### Compatibility Profiles

Each profile describes a verified combination of:

- Hardware family
- Region
- System version
- HOME Menu revision
- Supported features

### Patch Management

Responsibilities:
- Verify compatibility before activation.
- Reject unknown HOME Menu revisions.
- Keep patches separate from the core application.
- Support disabling and rollback.
- Never silently apply an unverified patch.

## 6. HOME Menu Limit Feature

The main project feature must eventually support
the different HOME Menu implementations.

Requirements:

- Investigate the original icon limit.
- Investigate folder counting behavior.
- Investigate icon cache capacity.
- Preserve existing HOME Menu data.
- Support different hardware memory limits.
- Avoid modifying unsupported versions.

A separate verified implementation may be needed
for different HOME Menu revisions.

## 7. Performance Requirements

The original Nintendo 2DS is the minimum
performance target.

All implementations must consider:

- Available RAM
- CPU performance
- Graphics memory
- Storage space
- Startup time

New Nintendo 3DS hardware may use additional
optimizations when appropriate.

## 8. Safety Requirements

- No unverified system patches.
- No unnecessary NAND modifications.
- Backup and rollback procedures.
- Compatibility checks before activation.
- Clear error messages.
- Safe handling of unsupported versions.
- No automatic system modification without
  explicit user confirmation.

## 9. Testing Strategy

Testing must cover:

1. Original Nintendo 3DS
2. Nintendo 3DS XL
3. Original Nintendo 2DS
4. New Nintendo 3DS
5. New Nintendo 3DS XL
6. New Nintendo 2DS XL

Additional testing must cover supported regions
and system versions.

A compatibility profile may only be marked
verified after successful testing.

## 10. Current Development Status

Hardware compatibility:
Planned.

Region compatibility:
Planned.

System version detection:
Planned.

HOME Menu revision detection:
Research phase.

Universal HOME Menu limit patch:
Not implemented.

## 11. Main Development Principle

One project.

One shared codebase.

Multiple verified compatibility profiles.

No unsupported device or system version
may receive an experimental patch.
