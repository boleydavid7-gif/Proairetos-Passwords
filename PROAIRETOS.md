# ProairetOS Passwords development

## Boundaries

- Preserve upstream GPL and third-party notices; distribute corresponding source and build instructions with releases.
- Keep this native Qt application separate from the hosted ProairetOS interface. Never pass vault secrets to its renderer, telemetry, sync, or logs.
- Keep GNOME Keyring as the system Secret Service provider. Do not replace its D-Bus ownership.
- Preserve upstream cryptography, vault serialization, authentication, clipboard cleanup, and security tests. No custom cryptography.
- Use a distinct desktop identity, executable, configuration directory and package name before installing alongside upstream. Review single-instance IPC, browser native messaging identity and application paths before changing identifiers.
- Keep browser integration disabled for end users until Vela origin and native messaging compatibility are validated. Never expose a generic password IPC bridge.
- Use independently signed distribution packages and disable upstream binary update checks for the managed build. Track upstream security fixes; establish a stable upstream release baseline before shipping.

## Local development build (not a release)

Install the dependencies listed in INSTALL.md for Ubuntu. Configure with `cmake --preset proairetos-dev`, build with `cmake --build --preset proairetos-dev`, test with `ctest --preset proairetos-dev`. Run only against disposable test vaults and a separate test account until application identity isolation is complete. Do not install this baseline over existing KeePassXC.

## Next milestones

1. Verify Ubuntu 26.04 dependency resolution and upstream tests.
2. Isolate application identity and storage paths; implement distinct desktop launch metadata.
3. Develop native Lamplight styling and simplify existing Qt views without modifying security primitives.
4. Validate vault lock, clipboard expiry, password generation, import/export, and Vela integration.
5. Build reproducible DEB with corresponding source and signed updates.
