3DS Enhanced System (3DS-ES)

Project Specification – Version 1.0

⸻

1. Project Overview

3DS Enhanced System (3DS-ES) is a modification and enhancement project for the Nintendo 3DS family, specifically targeting the original Nintendo 2DS.

The objective is to extend the functionality of the original Nintendo HOME Menu and System Settings while preserving the original Nintendo design, user experience, and compatibility with existing homebrew applications.

The project will be developed using separate Luma3DS-compatible patches wherever technically possible.

3DS-ES is intended to feel like an enhanced version of the original Nintendo 3DS operating system rather than a completely different operating system.

Core principles

* Preserve the original Nintendo interface and visual identity.
* Expand existing system limitations.
* Maintain compatibility with existing homebrew applications.
* Avoid unnecessary modifications to original system components.
* Keep every feature independently testable.
* Avoid mandatory paid services or subscriptions.
* Keep the original SD card and personal installation safe.
* Make the system easy to use without complicated setup procedures.

⸻

2. HOME Menu Enhancements

The HOME Menu is one of the central components of 3DS-ES.

The objective is to expand its existing limitations while keeping its original appearance and functionality.

2.1 Folder and Application Limit

The original HOME Menu has a maximum limit of 300 HOME Menu icons.

Currently, applications inside folders still count individually toward this limit.

3DS-ES should change this behavior.

Desired functionality

* A folder should count as exactly one HOME Menu element.
* Applications inside folders should not individually increase the global HOME Menu icon count.
* A folder containing 61 applications should count as one element rather than 61.
* The system should allow significantly more applications to be organized through folders.
* Existing folder functionality, appearance, and navigation must remain unchanged.

The goal is to make the HOME Menu more flexible without redesigning it.

2.2 Expanded Badge Storage

The original Badge Arcade badge system has a storage limitation of approximately 1,000 installed badges.

3DS-ES should increase this limit to 10,000 simultaneously installed badges.

Desired functionality

* Support up to 10,000 installed badges.
* Preserve existing badges.
* Maintain compatibility with existing badge collections.
* Avoid badge corruption or accidental deletion.
* Ensure that badge management remains usable with larger collections.

The increased limit must be supported by an appropriately designed data-management system.

2.3 Expanded HOME Menu Badge Limit

The original HOME Menu has a limit of approximately 300 different badge designs available for placement.

3DS-ES should remove or substantially expand this limitation.

Desired functionality

* Allow an unlimited number of different badge designs to be available for placement.
* Allow users to access their complete badge collection.
* Preserve existing badge placement functionality.
* Maintain compatibility with existing badge-management applications.
* Avoid unnecessary memory consumption.

The installed badge limit and the number of different badge designs available on the HOME Menu must be treated as two separate technical limitations.

⸻

3. System Settings Enhancements

3DS-ES should extend the original Nintendo System Settings without changing its overall visual design.

3.1 Improved Storage Information

The original storage information should be expanded to display more precise and understandable storage measurements.

Desired functionality

Display storage values using the following units:

* Bytes (B)
* Kilobytes (KB)
* Megabytes (MB)
* Gigabytes (GB)
* Terabytes (TB)

Requirements

* Automatically select the appropriate unit.
* Display readable storage values.
* Preserve the original storage information.
* Avoid inaccurate rounding.
* Support larger storage capacities where technically applicable.

3.2 Multiple Proxy Profiles

The original network configuration should be expanded to support multiple saved proxy configurations.

Desired functionality

* Store up to three different proxy profiles per network configuration.
* Give each profile an individual name.
* Select an existing profile without manually entering its information again.
* Switch between saved profiles.
* Edit and delete profiles.
* Preserve the original network connection functionality.

The original single-proxy configuration should remain available for compatibility.

⸻

4. Wireless Screen Streaming

Wireless screen streaming is one of the major additional features planned for 3DS-ES.

The objective is to make streaming the Nintendo 2DS screen significantly easier.

No complicated setup procedures, expensive hardware, or paid streaming services should be required.

The feature must be investigated specifically for the original Nintendo 2DS hardware.

4.1 PC and Laptop Streaming

Users should be able to stream their Nintendo 2DS screens wirelessly to a PC or laptop.

Desired functionality

* Establish a wireless connection over the local network.
* Provide an easy connection method.
* Allow connection through a browser link or dedicated receiver application.
* Display both Nintendo 2DS screens.
* Provide a stable and usable image.
* Minimize connection delays.
* Avoid complicated manual configuration.

4.2 Smartphone and Tablet Streaming

Users should also be able to view their Nintendo 2DS screens on mobile devices.

Desired connection method: QR Code

1. Open 3DS-ES Stream on the Nintendo 2DS.
2. Generate a temporary connection session.
3. Display a QR code on the Nintendo 2DS.
4. Scan the QR code using a smartphone or tablet.
5. Automatically open the corresponding streaming page.
6. Display the Nintendo 2DS screens in the mobile browser.

Requirements

* No dedicated mobile application should be necessary.
* The connection should work through a normal browser.
* No external streaming service should be required.
* The connection should use the local network whenever possible.
* Temporary connection credentials should protect the stream.

⸻

5. Discord Integration

3DS-ES should provide an integration with Discord.

The objective is to make it possible to stream Nintendo 2DS gameplay directly to Discord.

The experience should be similar in concept to 3DSPresence, but with actual screen streaming functionality.

5.1 Discord Account Linking

Desired functionality

* Connect an existing Discord account.
* Authenticate using an official Discord authorization process.
* Display the linked account.
* Allow users to disconnect their account.
* Avoid storing Discord passwords.

5.2 Discord Streaming

The objective is to allow users to broadcast their Nintendo 2DS screens through Discord.

Desired functionality

* Transfer the 2DS screen to a compatible receiver.
* Provide a Discord streaming bridge.
* Allow the receiver to supply the 2DS image as a Discord screen-sharing source.
* Support both Nintendo 2DS screens.
* Make the streaming process as simple as possible.

Important technical requirement

Discord streaming may require a PC or another compatible host device.

The original Nintendo 2DS should not be assumed to support Discord’s desktop streaming functionality natively.

The implementation must use official Discord interfaces and authentication methods.

⸻

6. Homebrew Compatibility

Homebrew compatibility is a mandatory requirement for the entire project.

Modifying the HOME Menu must not unnecessarily break existing homebrew applications.

The original Nintendo 3DS homebrew ecosystem should remain usable.

6.1 Anemone3DS Compatibility

Anemone3DS must continue working.

The following functions should remain available:

* Installing custom themes.
* Managing installed themes.
* Using shuffled themes.
* Installing custom splash screens.
* Managing badges.
* Maintaining existing theme collections.

6.2 General Homebrew Compatibility

Other existing homebrew applications should continue working wherever possible.

Requirements

* Preserve existing system interfaces.
* Avoid unnecessary changes to shared system components.
* Maintain compatibility with Luma3DS.
* Avoid breaking existing applications.
* Test compatibility after significant system modifications.

6.3 Theme Compatibility

All existing HOME Menu themes should continue functioning.

This includes:

* Custom backgrounds.
* Custom music.
* Custom icons.
* Custom folder appearances.
* Custom splash screens.

The original theme installation and management workflow should remain unchanged.

⸻

7. Technical Foundation

The project will initially target the following hardware and software configuration.

7.1 Target Hardware

* Original Nintendo 2DS.
* 32 GB microSD development card.
* Existing 64 GB private microSD card.

7.2 System Software

* Nintendo 3DS firmware: 11.17.0-50E.
* Luma3DS: 13.5.
* Boot9Strap-based custom firmware installation.

7.3 Development Environment

Development will primarily take place using:

* iPad as the main development device.
* Samsung Galaxy A22 as a secondary device.
* GitHub for source-code management.
* GitHub Codespaces or another free development environment.
* devkitARM and relevant Nintendo 3DS development tools.

No Windows or Linux computer is currently assumed to be available.

⸻

8. Separate Development and Testing Environment

A separate development environment is required to protect the existing Nintendo 2DS installation.

8.1 Private SD Card

The existing 64 GB microSD card contains the personal installation.

It must remain untouched during initial development.

8.2 Development SD Card

A separate 32 GB microSD card will be used for testing.

Requirements

* Separate development files.
* Separate homebrew applications where possible.
* Separate test configurations.
* Independent backups.
* Experimental patches must not be placed on the private SD card.

The ability to switch between the private and development environments by changing SD cards will be used as an additional safety measure.

Important: System-level changes stored internally on the console are not isolated by changing SD cards. Critical modifications must therefore receive additional safeguards.

⸻

9. Development and Patch Architecture

3DS-ES should use a modular architecture.

Each major feature should be developed independently.

Planned modules

* HOME Menu Enhancements.
* Folder Management.
* Badge Management.
* Storage Display.
* Proxy Profile Management.
* Wireless Streaming.
* Discord Integration.
* Homebrew Compatibility.

9.1 Patch Requirements

* Use Luma3DS-compatible patches where technically appropriate.
* Keep patches independently manageable.
* Document required firmware versions.
* Provide compatibility information.
* Test each modification separately.
* Avoid unnecessary modifications to original system files.
* Provide a way to disable experimental features.

Not every feature is guaranteed to be implementable as a simple IPS patch. Some may require additional homebrew applications or system components.

⸻

10. Development Roadmap

The project will be developed in several stages.

Phase 0 – Preparation

* Establish the development environment.
* Create the project repository.
* Document the system configuration.
* Prepare the separate test environment.

Phase 1 – Storage Display

* Investigate the original storage display.
* Design the expanded unit display.
* Develop and test the modification.

Phase 2 – Proxy Profiles

* Investigate the original proxy configuration.
* Design support for three saved profiles.
* Implement profile management.
* Test network compatibility.

Phase 3 – Badge System

* Investigate existing badge storage.
* Investigate the installed badge limitation.
* Investigate the HOME Menu badge limitation.
* Design an expanded badge-management system.
* Test compatibility with existing badge tools.

Phase 4 – HOME Menu

* Investigate the original folder system.
* Investigate the HOME Menu icon limitation.
* Develop the expanded folder behavior.
* Test existing HOME Menu functionality.

Phase 5 – Wireless Streaming

* Investigate screen capture capabilities on the original 2DS.
* Develop a streaming prototype.
* Investigate PC and browser receivers.
* Investigate QR-based mobile connections.
* Evaluate performance and latency.

Phase 6 – Discord Integration

* Investigate official Discord authentication.
* Develop the receiver-side Discord bridge.
* Test live screen sharing.

Phase 7 – Compatibility and Integration

* Test Anemone3DS.
* Test existing themes.
* Test existing homebrew applications.
* Integrate the completed modules.
* Perform stability testing.

Phase 8 – Release

* Prepare the final patch package.
* Document installation and recovery procedures.
* Publish version information.
* Provide compatibility documentation.

⸻

11. Project Requirements and Restrictions

The following requirements apply to the entire project.

1. No mandatory paid services.
2. No mandatory subscriptions.
3. Preserve the original Nintendo interface.
4. Maintain existing homebrew compatibility wherever technically possible.
5. Do not modify the private SD card during initial development.
6. Do not sacrifice existing badge or theme collections.
7. Test experimental modifications independently.
8. Document technical limitations honestly.
9. Avoid unnecessary system modifications.
10. Prioritize stability and recoverability over speed of development.

⸻

12. Current Project Status

Project: 3DS Enhanced System (3DS-ES)

Target: Original Nintendo 2DS

Firmware: 11.17.0-50E

Custom Firmware: Luma3DS 13.5

Development devices: iPad and Samsung Galaxy A22

Repository: 3DS-Verbessertes-System

Current stage: Project documentation and development environment preparation.

All listed features are development goals. Their technical feasibility, especially the expanded HOME Menu limits and wireless screen capture on the original 2DS, must be investigated before implementation.

⸻

End of Project Specification – Version 1.0
