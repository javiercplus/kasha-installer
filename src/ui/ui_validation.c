/*
 * ui_validation.c
 * Per-tab form validation and error dialog helpers
 */
#include "neko_installer.h"
#include "ui_internal.h"
#include <string.h>

const char* validate_tab(AppData *app, guint page_num) {
    int lang = app->current_lang;
    switch (page_num) {

    case 2: // Partitions — disk must be selected and a root partition must exist
        if (!app->selected_disk || strlen(app->selected_disk) == 0)
            return get_loc("val_select_disk", lang);
        {
            gboolean has_root = FALSE;
            GSList *l = app->part_config_list;
            while (l) {
                PartitionConfig *cfg = (PartitionConfig *)l->data;
                if (cfg->mountpoint && strcmp(cfg->mountpoint, "/") == 0)
                    has_root = TRUE;

                /* Reject duplicate assignments to the same concrete device
                 * (multiple /dev/NEW placeholders are valid and get separate slots). */
                if (cfg->device &&
                    strcmp(cfg->device, "/dev/NEW") != 0 &&
                    strcmp(cfg->device, "/dev/NEW_EFI") != 0) {
                    for (GSList *l2 = l->next; l2; l2 = l2->next) {
                        PartitionConfig *other = (PartitionConfig *)l2->data;
                        if (other->device && strcmp(cfg->device, other->device) == 0) {
                            return get_loc("val_duplicate_part", lang);
                        }
                    }
                }
                l = l->next;
            }
            if (!has_root)
                return get_loc("val_no_root", lang);
        }
        break;

    case 3: // Bootloader — GRUB disk must be selected
        if (gtk_combo_box_get_active(GTK_COMBO_BOX(app->grub_disk_combo)) < 0)
            return get_loc("val_grub_disk", lang);
        break;

    case 4: // System — hostname must not be empty
        {
            const gchar *hostname = gtk_entry_get_text(GTK_ENTRY(app->hostname_entry));
            if (!hostname || strlen(g_strstrip((gchar*)hostname)) == 0)
                return get_loc("val_hostname", lang);
        }
        break;

#ifdef HAS_DESKTOP_TAB
    case 5: // Desktop — always valid (optional)
        break;

    case 6: // Users — username, password, confirm and root password must be filled
#else
    case 5: // Users — username, password, confirm and root password must be filled
#endif
        {
            const gchar *username  = gtk_entry_get_text(GTK_ENTRY(app->user_login_entry));
            const gchar *password  = gtk_entry_get_text(GTK_ENTRY(app->user_pass_entry));
            const gchar *confirm   = gtk_entry_get_text(GTK_ENTRY(app->user_pass_confirm_entry));
            gboolean same_root     = app->chk_same_root_pass &&
                                     gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(app->chk_same_root_pass));
            const gchar *root_pass = same_root ? password
                                               : gtk_entry_get_text(GTK_ENTRY(app->root_pass_entry));

            if (!username || strlen(username) == 0)
                return get_loc("val_username", lang);
            if (!password || strlen(password) == 0)
                return get_loc("val_password", lang);
            if (!confirm  || strcmp(password, confirm) != 0)
                return get_loc("val_password_match", lang);
            if (!root_pass || strlen(root_pass) == 0)
                return get_loc("val_root_pass", lang);
        }
        break;

    default:
        break;
    }
    return NULL; // valid
}

void show_validation_error(AppData *app, const char *msg) {
    GtkWidget *dialog = gtk_message_dialog_new(
        GTK_WINDOW(app->window),
        GTK_DIALOG_MODAL | GTK_DIALOG_DESTROY_WITH_PARENT,
        GTK_MESSAGE_WARNING,
        GTK_BUTTONS_OK,
        "%s", msg);
    gtk_window_set_title(GTK_WINDOW(dialog), get_loc("val_incomplete", app->current_lang));
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}
