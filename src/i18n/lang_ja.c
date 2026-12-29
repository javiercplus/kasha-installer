/*
 * lang_ja.c
 * Japanese translations
 */
#include "lang.h"
#include <string.h>
#include <stddef.h>

static const LangInfo lang_ja = {
    .code = "ja",
    .name = "日本語",
    .language = "言語:",

    // Welcome
    .welcome_title = "Neko-Voidへようこそ",
    .welcome_body = "非公式のVoid Linuxリスピン、軽量で高速、ゲーム体験が可能。",
    .welcome_title_markup = "<span size='xx-large' weight='bold'>Neko-Voidへようこそ</span>",
    .welcome_body_markup = "<span size='large'>非公式のVoid Linuxリスピン、軽量で高速、ゲーム体験が可能。</span>",

    // Install Type
    .install_type_title = "インストールタイプを選択:",
    .clean_install = "ディスクを消去してインストール",
    .install_alongside = "共存インストール / 既存データを保持",
    .clean_install_desc = "選択したディスクのすべてのパーティションとデータを消去し、新しい構成を自動的に作成します。",
    .alongside_desc = "既存のOSとデータはそのまま保持されます。空き領域を使用し、必要に応じて既存のパーティションを縮小します。",
    .manual_desc = "手動モード: 下で設定したパーティション構成をそのまま使用します。",

    // Partitions
    .disk = "ディスク:",
    .disk_title = "ディスクを選択:",
    .disk_note = "注意: GPartedでパーティションを変更した後、下で設定できます。",
    .existing_parts = "既存のパーティション",
    .install_parts = "インストールパーティション",
    .manual_partitioning = "パーティションを手動で設定",
    .btn_add = "追加",
    .btn_edit = "編集",
    .btn_delete = "削除",
    .btn_reset = "リセット",
    .btn_gparted = "パーティショナー (GPointed)",
    .part_mount = "マウントポイント:",

    // Bootloader
    .boot_detect = "ファームウェアを検出中...",
    .grub_install = "GRUBをインストール:",

    // System
    .hostname = "ホスト名",
    .country = "国",
    .locale = "ロケール",
    .region = "地域",
    .city = "都市",
    .timezone = "タイムゾーン",

    // Users
    .root_pass = "rootパスワード",
    .user_account = "ユーザーアカウント",
    .fullname = "フルネーム",
    .username = "ユーザー名",
    .password = "パスワード",
    .confirm = "パスワード（確認）",
    .autologin = "自動ログインを有効にする",
    .same_root_pass = "管理者 (root) アカウントに同じパスワードを使用する",
    .ph_fullname = "例: Gon",
    .ph_username = "例: gon",
    .ph_password = "パスワードを入力",
    .ph_confirm = "パスワードを再入力",
    .ph_root_pass = "管理者パスワード",

    // Install
    .install_btn = "インストール開始",
    .reboot_btn = "システム再起動",
    .back = "戻る",
    .next = "次へ",

    // Privilege Manager
    .tab_privilege = "セキュリティ",
    .priv_title = "権限昇格",
    .priv_desc = "従来のsudoと軽量なdoasから選択:",
    .priv_sudo_label = "sudo",
    .priv_sudo_desc = "標準ツール。広く互換性があり、コードベースは複雑。",
    .priv_doas_label = "doas",
    .priv_doas_desc = "最小限の代替。よりシンプルで攻撃ベクトルが少ない。推奨。",
    
    // Tabs
    .tab_welcome = "ようこそ",
    .tab_install_type = "種別",
    .tab_partitions = "パーティション",
    .tab_bootloader = "ブート",
    .tab_system = "システム",
    .tab_desktop = "デスクトップ",
    .tab_users = "ユーザー",
    .tab_install = "インストール",
    
    // Desktop
    .desktop_title = "デスクトップ環境",
    .desktop_desc = "デスクトップのインストール方法を選択してください:",
    .d_local_label = "ローカル (デフォルト)",
    .d_default_desc = "ライブイメージをそのままコピーします。他のデスクトップはインストールされません。",
    .d_xfce_desc = "軽量かつ安定。古いハードウェアに最適です。",
    .d_niri_desc = "スクロールタイリング型のモダンな Wayland コンポジタ。",
    .d_kde_desc = "高機能でカスタマイズ性が高い。強力なツール群。",
    .d_icewm_desc = "非常に軽く、高速で省リソースなウィンドウマネージャ。",
    .d_i3_desc = "軽量で上級者向けのタイル型ウィンドウマネージャ。",
    .d_jwm_desc = "超軽量でレトロなスタイルのウィンドウマネージャ。",
    .d_mate_desc = "伝統的なデスクトップ、GNOME 2 の後継。",
    .d_labwc_desc = "スタッキング型 Wayland コンポジタ、Openbox 風。",
    .d_lxqt_desc = "Qt ベースの軽量デスクトップ環境。",

    // Partition dialog
    .select_partition = "パーティションを選択:",
    .filesystem = "ファイルシステム:",
    .mount_point = "マウントポイント:",
    .format_partition = "パーティションをフォーマット?",
    .encrypt_luks = "暗号化 (LUKS)?",
    .general = "一般",
    .encryption = "暗号化",
    .dialog_add = "パーティションを追加",
    .dialog_edit = "パーティションを編集",
    .dialog_update = "更新",
    .save = "_追加",
    .cancel = "_キャンセル",

    // Messages
    .error_root_password = "エラー: rootパスワードがありません。",
    .error_no_partitions = "エラー: パーティションが設定されていません。",
    .error_no_root = "エラー: ルート (/) パーティションが設定されていません。",
    .error_usr_not_supported = "エラー: /usrは別パーティションとしてサポートされていません!",
    .error_efi_partition = "エラー: EFIにはEFIシステムパーティション (/boot/efi) が必要です!",
    .error_no_disk = "最初にタブ1でディスクを選択してください！",
    .error_pass_mismatch = "暗号化パスワードが一致しないか、空です！",

    // Window title
    .window_title = "Kasha インストーラー - Neko Void",

    // Success
    .success_title = "NEKO-VOID 準備完了!!!",
    .success_body = "インストールが完了しました。\nシステムは再起動する準備ができました。",
    .success_reboot = "今すぐ再起動",

    // Validation messages
    .val_select_disk    = "続行する前にディスクを選択してください。",
    .val_no_root        = "ルート(/)パーティションが設定されていません。少なくとも1つ追加してください。",
    .val_grub_disk      = "GRUBをインストールするディスクを選択してください。",
    .val_hostname       = "ホスト名を入力してください。",
    .val_username       = "ユーザー名を入力してください。",
    .val_password       = "ユーザーパスワードを入力してください。",
    .val_password_match = "ユーザーパスワードが一致しません。",
    .val_root_pass      = "rootパスワードを入力してください。",
    .val_incomplete     = "設定が不完全です",
    .val_duplicate_part = "2つのマウントポイントで同じ既存パーティションを使用できません。'NEW' または別のパーティションを選択してください。",

    // Installation error popup
    .error_popup_title = "インストール失敗",
    .error_popup_body = "インストールが正常に完了しませんでした。ログをコピーして問題を報告できます。",
    .error_copy_log = "ログを_コピー",
    .error_send_log = "ログを_送信",
    .error_log_copied = "ログをクリップボードにコピーしました。",
    .error_report_link = "報告リンク:",
    .error_close = "_閉じる",
    .error_retry_btn = "インストールを再試行",

    // Installation step failures
    .error_partitioning_failed = "エラー: ディスクのパーティション作成に失敗しました!",
    .error_format_failed = "エラー: フォーマットとマウントに失敗しました!",
    .error_base_system_failed = "エラー: ベースシステムのインストールに失敗しました!",
    .error_system_config_failed = "エラー: システム設定に失敗しました!",
    .error_bootloader_failed = "エラー: ブートローダーのインストールに失敗しました!",
};

const LangInfo* lang_ja_module(void) {
    return &lang_ja;
}
