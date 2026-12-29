/*
 * neko_void.c
 * Neko-Void specific live-system cleanup and user customizations.
 *
 * This file is ONLY compiled in the normal build (without -DUNIVERSAL_BUILD).
 * In the universal build (make universal) none of these Neko-Void / Void-live
 * hooks are compiled or executed.
 */
#ifndef UNIVERSAL_BUILD

#include "neko_installer.h"
#include <stdio.h>

/* ------------------------------------------------------------------ *
 *  neko_cleanup_live_files                                            *
 *  Remove Void/Neko-Void live-only files from the target rootfs.      *
 * ------------------------------------------------------------------ */
void neko_cleanup_live_files(AppData *app, const char *TARGETDIR) {
    run_sync(app, "rm -f %s/usr/sbin/void-installer", TARGETDIR);
    run_sync(app, "rm -f %s/etc/sddm.conf", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  neko_cleanup_live_user                                             *
 *  Remove the Void/Neko-Void live user (anon) and live-session rules. *
 * ------------------------------------------------------------------ */
void neko_cleanup_live_user(AppData *app, const char *TARGETDIR) {
    // REMOVE LIVE USER FIRST (before creating new user to avoid UID conflicts)
    // Use -f (--force) because /proc is bind-mounted from the live host where
    // 'anon' (UID 1000) is actively running the live session. Without -f,
    // userdel refuses to delete 'anon' and leaves UID 1000 occupied.
    log_to_ui(app, "Removing live user (anon) from target system...", 0.72);
    if (run_sync(app, "chroot %s userdel -rf anon 2>/dev/null || chroot %s userdel -f anon 2>/dev/null", TARGETDIR, TARGETDIR) != 0) {
        log_to_ui(app, "WARNING: userdel anon failed, forcing removal...", 0.72);
    }
    run_sync(app, "chroot %s groupdel anon 2>/dev/null || true", TARGETDIR);
    run_sync(app, "rm -rf %s/home/anon 2>/dev/null || true", TARGETDIR);
    run_sync(app, "rm -f %s/var/spool/mail/anon 2>/dev/null || true", TARGETDIR);
    run_sync(app, "rm -f %s/etc/sudoers.d/99-void-live 2>/dev/null || true", TARGETDIR);
    run_sync(app, "sed -i 's|GETTY_ARGS=\"--noclear -a anon\"|GETTY_ARGS=\"--noclear\"|g' %s/etc/sv/agetty-tty1/conf 2>/dev/null || true", TARGETDIR);
    run_sync(app, "rm -f %s/etc/polkit-1/rules.d/void-live.rules 2>/dev/null || true", TARGETDIR);
}

/* ------------------------------------------------------------------ *
 *  neko_apply_user_customizations                                     *
 *  Apply Neko-Void desktop rice, themes, and Flatpak repo setup.      *
 * ------------------------------------------------------------------ */
void neko_apply_user_customizations(AppData *app, const char *TARGETDIR, const gchar *user_login) {
    log_to_ui(app, "Applying Neko Void customizations...", 0.85);

    // Add rice_set as autostart entry (script is already in the distro)
    log_to_ui(app, "Creating rice_set autostart entry...", 0.86);
    run_sync(app, "mkdir -p %s/home/%s/.config/autostart", TARGETDIR, user_login);
    run_sync(app, "printf '[Desktop Entry]\\nType=Application\\nName=Rice Set\\nExec=/usr/bin/rice_set\\nX-MATE-Autostart-enabled=true\\n' > %s/home/%s/.config/autostart/rice_set.desktop", TARGETDIR, user_login);

    // Copy themes if they exist
    run_sync(app, "mkdir -p %s/home/%s/.themes", TARGETDIR, user_login);
    run_sync(app, "cp -rf /home/anon/.themes/* %s/home/%s/.themes/ 2>/dev/null || true", TARGETDIR, user_login);

    // Initialize the system Flatpak repo (flathub + trinity)
    configure_flatpak_repo(app, TARGETDIR);

    // Comment out the xdg-user-dirs-update call inside rice_set so it
    // does not overwrite the localized directory names just created.
    log_to_ui(app, "Patching rice_set (disable xdg-user-dirs-update)...", 0.85);
    run_sync(app,
        "sed -i 's|^\\([[:space:]]*xdg-user-dirs-update.*\\)$|# \\1|' "
        "%s/usr/bin/rice_set 2>/dev/null || true", TARGETDIR);
}

#endif /* !UNIVERSAL_BUILD */
