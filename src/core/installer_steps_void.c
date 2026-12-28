/*
 * installer_steps_void.c
 * EXCLUSIVE Void Linux steps (xbps, native dracut, etc.)
 * This file is ONLY compiled in the normal build (without -DUNIVERSAL_BUILD).
 *
 * In the universal build (cmake -DUNIVERSAL_BUILD=ON or make universal)
 * this module is NOT included and stubs in installer_steps.c are used instead.
 */

#ifndef UNIVERSAL_BUILD   /* Guard in case it is included manually */

#include "neko_installer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* ------------------------------------------------------------------ *
 *  void_install_crypto_packages                                       *
 *  Install cryptsetup inside the chroot via xbps-install.            *
 * ------------------------------------------------------------------ */
void void_install_crypto_packages(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "[Void] Installing cryptsetup and lvm2 via xbps...", 0.55);
    run_sync(app, "chroot %s xbps-install -Sy --repository=https://repo-de.voidlinux.org/current/ cryptsetup lvm2", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  void_copy_xbps_keys                                               *
 *  Copy XBPS repository keys and xbps.d to the target.         *
 * ------------------------------------------------------------------ */
void void_copy_xbps_keys(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "[Void] Copying XBPS keys and xbps.d...", 0.56);
    run_sync(app, "cp -f /etc/xbps.d/* %s/etc/xbps.d/ 2>/dev/null || true", TARGETDIR);
    run_sync(app, "rm -f %s/etc/xbps.d/1-repository-neko.conf 2>/dev/null || true", TARGETDIR);
    run_sync(app, "rm -f %s/etc/xbps.d/10-neko-kernel-repo.conf 2>/dev/null || true", TARGETDIR);
    run_sync(app, "mkdir -p %s/var/db/xbps/keys", TARGETDIR);
    run_sync(app, "wget -O %s/var/db/xbps/keys/3a:23:f2:2d:5e:d1:ab:f5:3f:01:6f:a6:50:9f:15:64.plist -4 https://nekovoid.vercel.app/dd/key", TARGETDIR);
    run_sync(app, "cp -rf /var/db/xbps/keys/*.plist %s/var/db/xbps/keys/", TARGETDIR); 
    run_sync(app, "cp -a /usr/share/xbps.d %s/usr/share/ 2>/dev/null", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  void_reconfigure_base                                              *
 *  Reconfigure base packages with xbps-reconfigure.               *
 * ------------------------------------------------------------------ */
void void_reconfigure_base(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "[Void] Reconfiguring base packages (xbps-reconfigure)...", 0.63);
    run_sync(app, "xbps-reconfigure -r %s -f base-files 2>/dev/null", TARGETDIR);
    /* -f is CRITICAL: without it xbps-reconfigure -a only touches packages
     * that are still in "unpacked" state.  The kernel is already fully
     * installed → its INSTALL hook (which runs dracut) never fires → no
     * initramfs is generated.  -f forces reconfigure of ALL packages
     * regardless of state, same as the LUKS path (void_install_dracut_luks). */
    run_sync(app, "chroot %s xbps-reconfigure -fa", TARGETDIR);
    run_sync(app, "chroot %s xbps-install -S", TARGETDIR);
    run_sync(app, "chroot %s xbps-install -Syu --repository=https://repo-de.voidlinux.org/current/ --repository=https://github.com/Neko-Void-Linux/repo-neko/releases/download/stable xbps", TARGETDIR);
   /* run_sync(app, "chroot %s xbps-install -Syu --repository=https://repo-de.voidlinux.org/current/ --repository=https://github.com/Neko-Void-Linux/repo-neko/releases/download/stable", TARGETDIR);
*/
    run_sync(app, "chroot %s xbps-install -Syu --repository=https://repo-de.voidlinux.org/current/ --repository=https://github.com/Neko-Void-Linux/repo-neko/releases/download/stable kyoz soar git curl neko-themes Neko-Wizard xmirror ntfs-3g vouru", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  void_remove_live_packages                                          *
 *  Remove temporary live packages with xbps-remove.             *
 * ------------------------------------------------------------------ */
void void_remove_live_packages(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "[Void] Removing temporary live packages (xbps-remove)...", 0.70);
    run_sync(app,"chroot %s xmirror --set https://mirrors.summithq.com/voidlinux/", TARGETDIR);
    run_sync(app, "chroot %s xbps-remove -Ry dialog xtools-minimal espeakup brltty 2>/dev/null", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  void_reconfigure_locales                                           *
 *  Enable locale in libc-locales and reconfigure via xbps.        *
 * ------------------------------------------------------------------ */
void void_reconfigure_locales(AppData *app, const char *TARGETDIR, const char *locale) {
    log_to_ui(app, "[Void] Enabling locale in libc-locales...", 0.76);
    run_sync(app, "sed -i 's|^#%s |%s |' %s/etc/default/libc-locales 2>/dev/null || true",
             locale, locale, TARGETDIR);
    run_sync(app, "chroot %s xbps-reconfigure -f glibc-locales", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  void_copy_xbpsd_config                                             *
 *  Copy /etc/xbps.d from live to target (mirrors, etc.).             *
 * ------------------------------------------------------------------ */
void void_copy_xbpsd_config(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "[Void] Copying xbps.d configuration...", 0.85);
    run_sync(app, "mkdir -p %s/etc/xbps.d", TARGETDIR);
    /* Copy live mirror configuration so the installed system inherits the
     * same xbps.d setup (ignorepackages, repository overrides, etc.).
     * desktop-set.sh uses its own hardcoded REPO, so this primarily helps
     * the user's post-install xbps-install/xbps-query calls. */
    run_sync(app, "cp -f /etc/xbps.d/* %s/etc/xbps.d/ 2>/dev/null || true", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  void_install_grub_efi_pkg                                          *
 *  Install grub-{arch}-efi package via xbps-install.              *
 * ------------------------------------------------------------------ */
void void_install_grub_efi_pkg(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "[Void] Downloading GRUB EFI support via xbps...", 0.91);
    if (strcmp(app->efi_target, "x86_64-efi") == 0) {
        run_sync(app, "chroot %s xbps-install -Sy --repository=https://repo-de.voidlinux.org/current/ grub-x86_64-efi", TARGETDIR);
    } else {
        run_sync(app, "chroot %s xbps-install -Sy --repository=https://repo-de.voidlinux.org/current/ grub-i386-efi", TARGETDIR);
    }
}

/* ------------------------------------------------------------------ *
 *  void_install_osprober                                              *
 *  Install os-prober and ntfs-3g for dual boot detection.          *
 * ------------------------------------------------------------------ */
void void_install_osprober(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "[Void] Installing os-prober and ntfs-3g via xbps...", 0.92);
    run_sync(app, "chroot %s xbps-install -Sy --repository=https://repo-de.voidlinux.org/current/ os-prober ntfs-3g 2>/dev/null || true", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  void_install_dracut_luks                                           *
 *  Install dracut and regenerate initramfs for LUKS.                 *
 * ------------------------------------------------------------------ */
void void_install_dracut_luks(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "[Void] Ensuring dracut is installed via xbps...", 0.935);
    run_sync(app, "chroot %s xbps-install -Sy --repository=https://repo-de.voidlinux.org/current/ dracut 2>/dev/null || true", TARGETDIR);
    /* Ensure modules.dep exists before dracut runs via xbps-reconfigure */
    run_sync(app, "chroot %s sh -c 'for kver in $(ls /usr/lib/modules/); do depmod -a \"$kver\"; done'", TARGETDIR);
    /* xbps-reconfigure -fa regenerates every kernel's initramfs (dracut is run
     * by the kernel package's INSTALL hook, honoring dracut.conf.d). Do NOT
     * fall back to a manual `dracut --force`: it hangs and can yield an
     * initramfs that fails to load. */
    run_sync(app, "chroot %s xbps-reconfigure -fa 2>/dev/null || true", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  void_install_grub_bios_pkg                                          *
 *  Install grub-i386-pc package for MBR/Legacy BIOS boot.             *
 * ------------------------------------------------------------------ */
void void_install_grub_bios_pkg(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "[Void] Installing GRUB BIOS (i386-pc) support via xbps...", 0.91);
    run_sync(app, "chroot %s xbps-install -Sy --repository=https://repo-de.voidlinux.org/current/ grub-i386-pc", TARGETDIR);
}

#endif /* !UNIVERSAL_BUILD */
