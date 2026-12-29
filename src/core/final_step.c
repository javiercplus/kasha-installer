/*
 * FINAL STEPS THE FINAL BOSS BABY
 */
#include "neko_installer.h"
#include <stdlib.h>
#include <string.h>

int step_finalize(AppData *app, const char *TARGETDIR) {
    log_to_ui(app, "Syncing...", 0.95);
    system("sync");

    // Disable swap partitions before unmounting
    GSList *sw = app->part_config_list;
    while(sw) {
        PartitionConfig *pc = (PartitionConfig*)sw->data;
        if (strcmp(pc->fstype, "swap") == 0) {
            run_sync(app, "swapoff %s 2>/dev/null", pc->device);
        }
        sw = sw->next;
    }

    run_sync(app, "umount -R %s", TARGETDIR);

    // CLOSE LUKS DEVICES
    GSList *chk = app->part_config_list;
    while(chk) {
        PartitionConfig *pc = (PartitionConfig*)chk->data;
        if(pc->encrypt && pc->device) {
            gchar *mapper_name = g_path_get_basename(pc->device);
            log_to_ui_printf(app, "Closing encrypted device %s...", mapper_name);
            run_sync(app, "cryptsetup close %s 2>/dev/null || true", mapper_name);
            g_free(mapper_name);
        }
        chk = chk->next;
    }
    return 0;
}
