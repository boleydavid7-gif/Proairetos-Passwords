# Development package (Ubuntu 26.04 amd64)

Use the upstream INSTALL.md build dependencies, plus ninja, dpkg-dev, xvfb, xauth and Qt Wayland. Run `bash packaging/proairetos/build-deb.sh` from the checkout. The script runs the upstream tests before assembling a local DEB. It does not install or publish anything.

The package keeps upstream files inside /opt/proairetos-passwords, with its own system launcher and icon. The internal binary remains keepassxc to avoid changing upstream test paths. Browser, SSH agent, Secret Service, network icon fetching and upstream update checks are disabled in this development build until the relevant integrations are isolated and reviewed. The UI retains native Qt light/dark styling. No passwords are stored by the desktop shell.

Use disposable KDBX files only. Co-installation and all remaining IPC/resource references must be audited and tested before release. The next pass must use a verified stable upstream baseline, preserve notices, and provide corresponding source for distributed binaries.
