# Kasha Installer — Installation Architecture

## Pipeline Overview

```
step_partitioning()
  └─▶ step_format_and_mount()
        └─▶ step_install_base_system()
              └─▶ step_configure_system()
                    └─▶ step_install_bootloader()
                          └─▶ step_finalize()
```

---

## Module Responsibilities

| Module | Responsibility | Build Scope |
|---|---|---|
| `src/core/step_partition.c` | Disk partitioning (`sfdisk`, dual-boot resize) | All builds |
| `src/core/step_format.c` | LUKS formatting/opening + `mkfs.*` + mounting | All builds |
| `src/core/fstab_crypttab.c` | `/etc/fstab` and `/etc/crypttab` generation | All builds |
| `src/core/step_base_system.c` | Live rootfs `tar` copy, permissions, VFS bind-mounts, initramfs | All builds |
| `src/core/step_config_system.c` | Hostname, locale, keyboard, timezone, users, privileges, autologin | All builds |
| `src/core/step_bootloader.c` | GRUB (EFI/BIOS), LUKS keyfile/GRUB config, `os-prober`, initramfs LUKS | All builds |
| `src/core/final_step.c` | `sync`, `swapoff`, `umount -R`, `cryptsetup close` | All builds |
| `src/core/installer_steps_void.c` | XBPS packages, keys, `xbps-reconfigure` | Void / Neko-Void only |
| `src/core/neko_void.c` | `anon` live cleanup, `rice_set` autostart, themes | Void / Neko-Void only |
| `src/core/flatpak-config.c` | OSTree repo reset + `flathub`/`trinity` remotes | Void / Neko-Void only |
| `src/core/rootfs-base.c` | Downloadable rootfs bootstrap (when Desktop != Local) | Desktop build only |
| `src/core/desktops-setup.c` | Desktop environment setup via `neko-desktops` | Desktop build only |

---

## Key Invariants & Design Decisions

1. **System directory permissions (`install_base_fix_permissions`)**:
   Live rootfs images may have `uid/gid 1000` on `/etc`, `/usr`, `/etc/default`. `tar --preserve-permissions` carries that ownership to the target, causing `xbps-install`, `grub-install`, and `dracut` warnings or failures. Ownership is reset to `0:0` immediately after extraction.

2. **Generic initramfs (`install_base_initramfs`)**:
   In Void/Neko-Void builds, `/etc/dracut.conf.d/01-neko.conf` forces `hostonly=no` with `ahci` and `xfs` (plus `crypt dm lvm` when LUKS is enabled) before `xbps-reconfigure -fa`, preventing kernel hooks from generating a hostonly initramfs tied to the live USB.
   In `UNIVERSAL_BUILD`, `universal_rebuild_initramfs()` auto-detects `dracut` (writing `01-kasha.conf`), `mkinitcpio`, or `update-initramfs`.

3. **LUKS + `/boot` split**:
   - **Plain separate `/boot`**: GRUB reads kernel/initramfs unencrypted, so no `/boot/volume.key` is created; `crypttab` uses `none` and the initramfs prompts for the passphrase once.
   - **Encrypted `/boot` (inside `/`)**: `GRUB_ENABLE_CRYPTODISK=y` is enabled and a random `/boot/volume.key` is generated and added to LUKS so the user enters the passphrase only once (in GRUB).

4. **Desktop before user creation (`step_configure_system`)**:
   Desktop setup populates `/etc/skel` before `useradd -m`, so the created user inherits dotfiles automatically. Autologin configuration runs **last** so nothing overwrites DM config or `autologin` / `nopasswdlogin` group membership.

5. **Bootloader ordering (`step_install_bootloader`)**:
   `bootloader_dracut_luks()` regenerates the initramfs **before** `grub-mkconfig` so GRUB menu entries reference the LUKS-enabled initramfs.
