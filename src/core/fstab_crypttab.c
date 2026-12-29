/*
 * fstab_crypttab.c
 * Generation of /etc/fstab and /etc/crypttab for the target system
 */
#include "neko_installer.h"
#include <stdio.h>
#include <string.h>

typedef struct {
    const char *fstype;
    const char *opts;
    int pass_nonroot;
    int pass_root;
} FstabFsRule;

static const FstabFsRule* find_fstab_rule(const char *fstype) {
    static const FstabFsRule rules[] = {
        { "swap",  "sw",          0, 0 },
        { "btrfs", "defaults",    0, 0 },
        { "xfs",   "defaults",    0, 0 },
        { "f2fs",  "defaults",    0, 0 },
        { "vfat",  "umask=0077",  2, 1 },
        { "fat32", "umask=0077",  2, 1 },
    };
    if (!fstype) return NULL;
    for (size_t i = 0; i < sizeof(rules) / sizeof(rules[0]); i++) {
        if (strcmp(fstype, rules[i].fstype) == 0)
            return &rules[i];
    }
    return NULL;
}

void generate_fstab(AppData *app, const char *target_dir) {
    gchar *fstab_path = g_strdup_printf("%s/etc/fstab", target_dir);
    FILE *fp = fopen(fstab_path, "w");
    if (!fp) {
        log_to_ui(app, "ERROR: Could not write to /etc/fstab!", 0.0);
        g_free(fstab_path);
        return;
    }

    log_to_ui(app, "Generating /etc/fstab...", 0.65);

    fprintf(fp, "# /etc/fstab: static file system information.\n");
    fprintf(fp, "#\n");
    fprintf(fp, "# <file system> <mount point>   <type>  <options>       <dump>  <pass>\n\n");

    GSList *l = app->part_config_list;
    while (l) {
        PartitionConfig *conf = (PartitionConfig*)l->data;

        /* For encrypted partitions use the mapper device path directly;
         * crypttab opens the LUKS container before fstab is processed. */
        char *fs_spec = NULL;
        if (conf->encrypt) {
            fs_spec = g_strdup(conf->device);
        } else {
            char *uuid = get_uuid(conf->device);
            if (uuid) {
                fs_spec = g_strdup_printf("UUID=%s", uuid);
                g_free(uuid);
            } else {
                log_to_ui_printf(app, "Warning: No UUID for %s, using device path.", conf->device);
                fs_spec = g_strdup(conf->device);
            }
        }

        /* Detect the filesystem actually present on the block device so a
         * reused non-formatted partition (e.g. XFS) does not get written as ext4. */
        gchar *fstype = NULL;
        if (strcmp(conf->fstype, "swap") != 0) {
            char real_fs[64] = {0};
            get_partition_fstype(conf->device, real_fs, sizeof(real_fs));
            g_strstrip(real_fs);
            if (strlen(real_fs) > 0) {
                if (strcmp(real_fs, conf->fstype) != 0) {
                    log_to_ui_printf(app, "fstab: %s is %s on disk (configured as %s), using %s.",
                                     conf->device, real_fs, conf->fstype, real_fs);
                }
                fstype = g_strdup(real_fs);
            }
        }
        if (!fstype) fstype = g_strdup(conf->fstype);

        gboolean is_root = (strcmp(conf->mountpoint, "/") == 0);
        const FstabFsRule *rule = find_fstab_rule(fstype);
        const char *opts = rule ? rule->opts : "defaults";
        int pass = rule ? (is_root ? rule->pass_root : rule->pass_nonroot) : (is_root ? 1 : 2);
        const char *mp = (strcmp(fstype, "swap") == 0) ? "none" : conf->mountpoint;

        fprintf(fp, "%s\t%s\t%s\t%s\t0\t%d\n", fs_spec, mp, fstype, opts, pass);

        g_free(fstype);
        g_free(fs_spec);
        l = l->next;
    }

    fprintf(fp, "\n# tmpfs\ntmpfs\t/tmp\ttmpfs\tdefaults,nosuid,nodev\t0\t0\n");

    fclose(fp);
    g_free(fstab_path);
}

void generate_crypttab(AppData *app, const char *target_dir) {
    gboolean has_crypto = FALSE;
    GSList *l = app->part_config_list;
    while (l) {
        PartitionConfig *conf = (PartitionConfig*)l->data;
        if (conf->encrypt) { has_crypto = TRUE; break; }
        l = l->next;
    }

    if (!has_crypto) return;

    gchar *crypttab_path = g_strdup_printf("%s/etc/crypttab", target_dir);
    FILE *fp = fopen(crypttab_path, "w");
    if (!fp) {
        log_to_ui(app, "ERROR: Could not write to /etc/crypttab!", 0.0);
        g_free(crypttab_path);
        return;
    }

    log_to_ui(app, "Generating /etc/crypttab...", 0.66);

    fprintf(fp, "# /etc/crypttab: encrypted block devices\n");
    fprintf(fp, "# <mapper name> <device> <key file> <options>\n\n");

    /* Plain /boot has no keyfile so initramfs prompts for the passphrase;
     * encrypted /boot uses /boot/volume.key so passphrase is only entered once. */
    gboolean unencrypted_boot = has_separate_unencrypted_boot(app);
    const char *key_file = unencrypted_boot ? "none" : "/boot/volume.key";

    l = app->part_config_list;
    while (l) {
        PartitionConfig *conf = (PartitionConfig*)l->data;
        if (conf->encrypt && conf->luks_pass && conf->luks_uuid) {
            gchar *mapper_name = g_path_get_basename(conf->device);
            fprintf(fp, "%s UUID=%s %s luks\n", mapper_name, conf->luks_uuid, key_file);
            g_free(mapper_name);
        }
        l = l->next;
    }

    fclose(fp);
    g_free(crypttab_path);
}
