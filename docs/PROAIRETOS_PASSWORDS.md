# ProairetOS Passwords — foundation

Base: upstream KeePassXC development commit 2bc4c186808a877226d3ec5bc1ed247d0dccc70e. Keep the GPL v2-or-later license and upstream attribution. Track upstream security patches. Do not ship this development revision as a production password manager: select a verified stable release and apply the product changes there before packaging.

## Phase 1: identity
- User-facing window and Linux launcher name: ProairetOS Passwords.
- Keep native Qt UI, KDBX format, encryption, unlock logic, key derivation, memory protection, browser protocol and upstream tests intact.
- Keep upstream internal application IDs, config paths and binary name for this initial development pass; do not co-install with KeePassXC or use a real vault during this phase.

## Phase 2: packaging and isolation
- Separate executable, desktop ID, config/cache paths, IPC/socket/DBus identities and icon resources, auditing every reference and maintaining interoperable KDBX files.
- Build and run upstream unit and GUI tests on target Ubuntu; verify lock/unlock, wrong credentials, atomic save, clipboard expiry, auto-lock and migration on disposable vaults.
- Publish corresponding source and notices with any distributed binaries.

## Phase 3: native design
- Match the Lamplight utility icon, light/dark accent palette and restrained sidebar.
- Keep vault unlock and explicit consent in the native process; never transmit passwords or master credentials through the Electron renderer, cloud API, logs or telemetry.
- Preserve accessibility, keyboard shortcuts and existing security controls.

## Phase 4: desktop integration
- All Apps, dock, file association for .kdbx (only with user choice), Security shortcut.
- Vela browser integration through audited native messaging, with explicit vault pairing and origin checks; no automatic password export.
- Keyring integration only where supported and explicitly configured, without silently storing the vault master password.
- Optional encrypted vault file backup using existing ProairetOS file destinations; no plaintext vault backups.

## Release gates
- Stable upstream baseline, dependency audit, test results, independent review of security-sensitive changes, update channel and signed packages.
- Upstream compatibility and isolated-install tests before publishing.

## Consolidated native pass — development implementation

The opt-in `PROAIRETOS_PASSWORDS` build separates Linux config/state paths, instance socket and main-window service, disables shared browser/keyring/SSH/network features pending review, and stages upstream files in a private /opt prefix. A local Ubuntu 26.04 amd64 packaging script and branded launcher/icon are provided. Build, test, co-installation, stable baseline and full visual redesign remain release gates.

## Native visual pass

The isolated build now applies a Lamplight-inspired ink/light palette, blue-green selection, more generous sidebar rows, refined entry pane and toolbar, and a quick-access section using existing validated searches. Classic Qt styling remains available. All original actions and security-sensitive views are preserved. No custom search or cryptographic logic has been added. System accent synchronization, passkey navigation (browser disabled in this build), visual inspection and complete accessibility verification remain outstanding.

## Native visual refinement

The optional isolated build reads the same bounded appearance-only JSON file as the ProairetOS terminal. Auto theme follows the session's dark/light setting; explicit light/dark choices are respected. Validated accent colors are applied with contrast-selected foregrounds; invalid data falls back to the native palette. The unlock form, entry preview, accessibility names and editor spacing are refined without changing unlock, masking or save behavior. Live refresh and layouts still require runtime testing.
