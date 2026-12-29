# Manual de Configuración y Compilación — Kasha Installer

Guía directa para personalizar imágenes, marca y compilar el instalador.

---

## 1. Dependencias de compilación

Instala las herramientas y cabeceras necesarias antes de compilar:

- **Compiler & build**: `gcc`, `make`, `pkg-config`
- **GTK 3**: `gtk+3-devel` (Void) / `libgtk-3-dev` (Debian/Ubuntu) / `gtk3` (Arch)
- **Conversión de imágenes**: `xxd` (incluido en `vim-common` o paquete `xxd`)

---

## 2. Configurar Logo e Imagen de Usuario

Las imágenes se embeben en el binario como arreglos C dentro de `include/`.

### A. Logo principal (pantalla de bienvenida)
1. Reemplaza el archivo `logo.png` en la raíz del proyecto (formato PNG recomendado, ~256x256 px).
2. Ejecuta el script incluido para regenerar `include/logo.h`:
   ```bash
   ./logo-convert
   ```
   *(Internamente ejecuta `xxd -i logo.png > include/logo.h` y genera `logo_png[]` y `logo_png_len`.)*

### B. Imagen de la pestaña Usuarios
1. Reemplaza o crea tu imagen PNG (por ejemplo `assets/user.png`).
2. Convierte la imagen a `include/users_img.h` asegurándote de que los símbolos se llamen **`users_img_png`** y **`users_img_png_len`**:
   ```bash
   xxd -i -n users_img_png assets/user.png > include/users_img.h
   ```
   > Si tu versión de `xxd` no soporta `-n`, genera el archivo con `xxd -i assets/user.png > include/users_img.h` y renombra el arreglo y la variable de longitud a `users_img_png` y `users_img_png_len`.

---

## 3. Configurar marca, textos e idioma

### A. Nombre de la distro y textos de la interfaz
Edita los archivos de idioma en `src/i18n/`:
- `src/i18n/lang_en.c` (Inglés)
- `src/i18n/lang_es.c` (Español)
- `src/i18n/lang_ja.c` (Japonés)
- `src/i18n/lang_it.c` (Italiano)

Campos principales a cambiar en cada archivo:
- `.welcome_title` / `.welcome_title_markup`
- `.welcome_body` / `.welcome_body_markup`
- `.window_title`
- `.success_title`

### B. Nombre de la entrada UEFI / GRUB (`bootloader-id`)
En `include/neko_installer.h` se define `KASHA_BOOTLOADER_ID`:
- Build normal: `"NekoVoid"`
- Build universal: `"Linux"`

Cámbialo allí si deseas otro identificador en `/EFI/<ID>` y `efibootmgr`.

### C. Personalizaciones exclusivas de Neko-Void
Todo lo propio de Neko-Void está separado en:
- `src/core/neko_void.c`: limpieza de usuario live (`anon`), autostart de `rice_set`, copia de `/home/anon/.themes` y parcheo de `xdg-user-dirs-update`.
- `src/core/flatpak-config.c`: inicialización de `/var/lib/flatpak` y agregado del remoto `trinity` + `flathub`.
- `src/core/installer_steps_void.c`: comandos `xbps-install`, `xbps-remove`, `xbps-reconfigure` y llaves XBPS.

---

## 4. Compilar

### Opción 1: Build normal (Void Linux / Neko-Void completo)
Incluye la pestaña **Desktop**, descarga de rootfs, XBPS y personalizaciones de Neko-Void:
```bash
make clean && make
```
Genera el binario: `./neko_installer`

### Opción 2: Build sin pestaña Desktop (Void Linux / copia local)
Omite la pestaña Desktop y siempre clona el sistema live tal cual:
```bash
make clean && make NO_DESKTOP_TAB=1
```
Genera el binario: `./neko_installer`

### Opción 3: Build Universal (otras distribuciones Linux)
Compila **sin** XBPS, **sin** `neko_void.c`, **sin** `flatpak-config.c` y **sin** dependencias de runit:
- Usa `/etc/vconsole.conf` para teclado en consola.
- Configura `sudo` o `doas` sin llamar a `xbps`.
- Detecta automáticamente `dracut`, `mkinitcpio` o `update-initramfs` para regenerar el initramfs.
- Detecta SDDM/LightDM/emptty de forma genérica.

```bash
make clean && make universal
```
Genera el binario: `./neko_installer_universal`

---

## 5. Ejecutar

El instalador requiere permisos de `root` para particionar y montar discos:
```bash
sudo ./neko_installer
# o para el build universal:
sudo ./neko_installer_universal
```

Para modo prueba (sin modificar discos reales):
```bash
./neko_installer --debug
```
