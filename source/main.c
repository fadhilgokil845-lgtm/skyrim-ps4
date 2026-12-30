// Skyrim SE Bahasa Indonesia - Lightweight Single-File Redirector PRX for PS4 GoldHEN
// ONLY redirects "skyrim - interface.bsa" -> "/data/GoldHEN/AFR/CUSA05486/data/skyrim - interface.bsa"
// Leaves all other files untouched so Skyrim never hangs on loading screens.

#include <Common.h>
#include <orbis/libkernel.h>

#define attr_public __attribute__((visibility("default")))
#define attr_module_hidden __attribute__((weak)) __attribute__((visibility("hidden")))
#define TEX_ICON_SYSTEM "cxml://psnotification/tex_icon_system"

attr_public const char *g_pluginName = "skyrim_indo";
attr_public const char *g_pluginDesc = "Skyrim SE Bahasa Indonesia Redirector (CUSA05486)";
attr_public const char *g_pluginAuth = "@FadhilRagnar";
attr_public uint32_t g_pluginVersion = 0x00000100; // 1.00

#define REDIR_TARGET "/data/GoldHEN/AFR/CUSA05486/data/skyrim - interface.bsa"

HOOK_INIT(sceKernelOpen);

static volatile int g_notified = 0;

static void ps4_notify(const char *msg) {
    OrbisNotificationRequest buf;
    memset(&buf, 0, sizeof(buf));
    buf.type = NotificationRequest;
    buf.unk3 = 0;
    buf.useIconImageUri = 1;
    buf.targetId = -1;
    strncpy(buf.message, msg, sizeof(buf.message) - 1);
    strncpy(buf.iconUri, TEX_ICON_SYSTEM, sizeof(buf.iconUri) - 1);
    sceKernelSendNotificationRequest(0, &buf, sizeof(buf), 0);
}

static int str_contains_ci(const char *haystack, const char *needle) {
    if (!haystack || !needle) return 0;
    for (const char *h = haystack; *h; h++) {
        const char *a = h;
        const char *b = needle;
        while (*a && *b) {
            char ca = (*a >= 'A' && *a <= 'Z') ? (*a + 32) : *a;
            char cb = (*b >= 'A' && *b <= 'Z') ? (*b + 32) : *b;
            if (ca != cb) break;
            a++;
            b++;
        }
        if (*b == '\0') return 1;
    }
    return 0;
}

int32_t sceKernelOpen_hook(const char *path, int32_t flags, OrbisKernelMode mode) {
    if (path && str_contains_ci(path, "skyrim - interface.bsa")) {
        int32_t fd = HOOK_CONTINUE(sceKernelOpen,
                                   int32_t (*)(const char *, int32_t, OrbisKernelMode),
                                   REDIR_TARGET, flags, mode);
        if (fd >= 0) {
            if (!g_notified) {
                g_notified = 1;
                ps4_notify("Skyrim Indo AKTIF! (@FadhilRagnar)");
            }
            return fd;
        }
    }
    return HOOK_CONTINUE(sceKernelOpen,
                         int32_t (*)(const char *, int32_t, OrbisKernelMode),
                         path, flags, mode);
}

int32_t attr_public __attribute__((force_align_arg_pointer)) plugin_load(int32_t argc, const char *argv[]) {
    (void)argc;
    (void)argv;
    HOOK32(sceKernelOpen);
    return 0;
}

int32_t attr_public __attribute__((force_align_arg_pointer)) plugin_unload(int32_t argc, const char *argv[]) {
    (void)argc;
    (void)argv;
    UNHOOK(sceKernelOpen);
    return 0;
}

int32_t attr_module_hidden module_start(int64_t argc, const void *args) {
    (void)argc;
    (void)args;
    return 0;
}

int32_t attr_module_hidden module_stop(int64_t argc, const void *args) {
    (void)argc;
    (void)args;
    return 0;
}
