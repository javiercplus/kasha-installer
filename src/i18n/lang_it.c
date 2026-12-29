/*
 * lang_it.c
 * Italian translations
 */
#include "lang.h"
#include <string.h>
#include <stddef.h>

static const LangInfo lang_it = {
    .code = "it",
    .name = "Italiano",
    .language = "Lingua:",

    // Welcome
    .welcome_title = "Benvenuto in Neko-Void",
    .welcome_body = "Una respin non ufficiale di Void Linux, leggera, veloce e pronta per il gaming.",
    .welcome_title_markup = "<span size='xx-large' weight='bold'>Benvenuto in Neko-Void</span>",
    .welcome_body_markup = "<span size='large'>Una respin non ufficiale di Void Linux, leggera, veloce e pronta per il gaming.</span>",

    // Install Type
    .install_type_title = "Seleziona il tipo di installazione:",
    .clean_install = "Cancella il disco e installa",
    .install_alongside = "Installa a fianco / Mantieni i dati esistenti",
    .clean_install_desc = "Elimina tutte le partizioni e i dati sul disco selezionato, creando automaticamente un nuovo schema.",
    .alongside_desc = "Mantiene intatti il sistema operativo e i dati esistenti. Usa lo spazio libero o riduce una partizione esistente se necessario.",
    .manual_desc = "Modalità manuale: verrà utilizzata esattamente la tabella delle partizioni configurata qui sotto.",

    // Partitions
    .disk = "Disco:",
    .disk_title = "Seleziona Disco:",
    .disk_note = "Nota: Puoi modificare le partizioni con GParted e poi configurarle qui sotto.",
    .existing_parts = "Partizioni Esistenti",
    .install_parts = "Partizioni di Installazione",
    .manual_partitioning = "Configura le partizioni manualmente",
    .btn_add = "Aggiungi",
    .btn_edit = "Modifica",
    .btn_delete = "Elimina",
    .btn_reset = "Ripristina",
    .btn_gparted = "Partiziona (GParted)",
    .part_mount = "Punti di Montaggio:",

    // Bootloader
    .boot_detect = "Rilevamento firmware...",
    .grub_install = "Installa GRUB su:",

    // System
    .hostname = "Nome host",
    .country = "Paese",
    .locale = "Lingua (Locale)",
    .region = "Regione",
    .city = "Città",
    .timezone = "Fuso orario",

    // Users
    .root_pass = "Password di root",
    .user_account = "Account utente",
    .fullname = "Nome completo",
    .username = "Nome utente",
    .password = "Password",
    .confirm = "Conferma password",
    .autologin = "Attiva accesso automatico",
    .same_root_pass = "Usa la stessa password per l'account amministratore (root)",
    .ph_fullname = "es. Gon",
    .ph_username = "es. gon",
    .ph_password = "Inserisci una password",
    .ph_confirm = "Ripeti la password",
    .ph_root_pass = "Password amministratore",

    // Install
    .install_btn = "Avvia Installazione",
    .reboot_btn = "Riavvia Sistema",
    .back = "Indietro",
    .next = "Avanti",

    // Privilege Manager
    .tab_privilege = "Sicurezza",
    .priv_title = "Elevazione dei Privilegi",
    .priv_desc = "Scegli tra il tradizionale sudo o il leggero doas:",
    .priv_sudo_label = "sudo",
    .priv_sudo_desc = "Strumento standard. Ampiamente compatibile, codice complesso.",
    .priv_doas_label = "doas",
    .priv_doas_desc = "Alternativa minimale. Più semplice, meno vettori di attacco. Consigliato.",

    // Tabs
    .tab_welcome = "Benvenuto",
    .tab_install_type = "Tipo Inst.",
    .tab_partitions = "Partizioni",
    .tab_bootloader = "Avvio",
    .tab_system = "Sistema",
    .tab_desktop = "Desktop",
    .tab_users = "Utenti",
    .tab_install = "Installa",

    // Desktop
    .desktop_title = "Ambiente Desktop",
    .desktop_desc = "Seleziona come installare il desktop:",
    .d_local_label = "Locale (predefinito)",
    .d_default_desc = "Copia l'immagine live così com'è. Non viene installato nessun altro desktop.",
    .d_xfce_desc = "Leggero e stabile. Ideale per hardware datato.",
    .d_niri_desc = "Compositore Wayland moderno a mosaico scorrevole.",
    .d_kde_desc = "Completo e personalizzabile. Strumenti potenti.",
    .d_icewm_desc = "Gestore di finestre molto leggero, veloce e a basso consumo.",
    .d_i3_desc = "Gestore di finestre a mosaico, minimale e per utenti esperti.",
    .d_jwm_desc = "Gestore di finestre ultraleggero dallo stile rétro.",
    .d_mate_desc = "Desktop tradizionale, continuazione di GNOME 2.",
    .d_labwc_desc = "Compositore Wayland a finestre sovrapposte, ispirato a Openbox.",
    .d_lxqt_desc = "Ambiente desktop leggero basato su Qt.",

    // Partition dialog
    .select_partition = "Seleziona partizione:",
    .filesystem = "Filesystem:",
    .mount_point = "Punto di montaggio:",
    .format_partition = "Formattare la partizione?",
    .encrypt_luks = "Cifrare (LUKS)?",
    .general = "Generale",
    .encryption = "Cifratura",
    .dialog_add = "Aggiungi partizione",
    .dialog_edit = "Modifica partizione",
    .dialog_update = "Aggiorna",
    .save = "_Aggiungi",
    .cancel = "_Annulla",

    // Messages
    .error_root_password = "Errore: Password di root mancante.",
    .error_no_partitions = "Errore: Nessuna partizione configurata.",
    .error_no_root = "Errore: Partizione root (/) non configurata.",
    .error_usr_not_supported = "Errore: /usr come partizione separata non è supportato!",
    .error_efi_partition = "Errore: È richiesta una partizione di sistema EFI (/boot/efi) per EFI!",
    .error_no_disk = "Seleziona prima un disco nella Scheda 1!",
    .error_pass_mismatch = "Le password di cifratura non corrispondono o sono vuote!",

    // Window title
    .window_title = "Kasha Installer - Neko Void",

    // Success
    .success_title = "NEKO-VOID è PRONTO!!!",
    .success_body = "Installazione completata con successo.\nIl sistema è pronto per il riavvio.",
    .success_reboot = "RIAVVIA ORA",

    // Validation messages
    .val_select_disk    = "Seleziona un disco prima di continuare.",
    .val_no_root        = "Nessuna partizione root (/) configurata. Aggiungi almeno una partizione root.",
    .val_grub_disk      = "Seleziona un disco per l'installazione di GRUB.",
    .val_hostname       = "Inserisci un nome host.",
    .val_username       = "Inserisci un nome utente.",
    .val_password       = "Inserisci una password utente.",
    .val_password_match = "Le password utente non corrispondono.",
    .val_root_pass      = "Inserisci una password di root.",
    .val_incomplete     = "Configurazione Incompleta",
    .val_duplicate_part = "Due punti di montaggio non possono usare la stessa partizione esistente. Seleziona 'NEW' o una partizione diversa.",

    // Installation error popup
    .error_popup_title = "Installazione Fallita",
    .error_popup_body = "L'installazione non è stata completata correttamente. Puoi copiare il registro e segnalare il problema.",
    .error_copy_log = "_Copia Registro",
    .error_send_log = "_Invia Registro",
    .error_log_copied = "Registro copiato negli appunti.",
    .error_report_link = "Link per segnalazione:",
    .error_close = "_Chiudi",
    .error_retry_btn = "Riprova Installazione",

    // Installation step failures
    .error_partitioning_failed = "Errore: Partizionamento del disco fallito!",
    .error_format_failed = "Errore: Formattazione e montaggio falliti!",
    .error_base_system_failed = "Errore: Installazione del sistema base fallita!",
    .error_system_config_failed = "Errore: Configurazione del sistema fallita!",
    .error_bootloader_failed = "Errore: Installazione del bootloader fallita!",
};

const LangInfo* lang_it_module(void) {
    return &lang_it;
}
