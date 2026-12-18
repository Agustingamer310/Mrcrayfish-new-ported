#include <jni.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <elf.h>
#include <link.h>

static void writeLog(const char* msg) {
    FILE* f = fopen("/sdcard/furniture_log.txt", "a");
    if (f) {
        fprintf(f, "%s\n", msg);
        fclose(f);
    }
}

static int dump_symbols_cb(struct dl_phdr_info* info, size_t size, void* data) {
    if (!info->dlpi_name || strstr(info->dlpi_name, "libminecraftpe.so") == NULL) {
        return 0;
    }

    char buf[256];
    snprintf(buf, sizeof(buf), "Lib encontrada: %s (base: %p)", info->dlpi_name, (void*)info->dlpi_addr);
    writeLog(buf);

    const Elf32_Dyn* dyn = NULL;
    for (int i = 0; i < info->dlpi_phnum; i++) {
        if (info->dlpi_phdr[i].p_type == PT_DYNAMIC) {
            dyn = (const Elf32_Dyn*)(info->dlpi_addr + info->dlpi_phdr[i].p_vaddr);
            break;
        }
    }
    if (!dyn) return 1;

    const Elf32_Sym* symtab = NULL;
    const char* strtab = NULL;
    size_t strsz = 0;

    for (const Elf32_Dyn* d = dyn; d->d_tag != DT_NULL; d++) {
        if (d->d_tag == DT_SYMTAB) symtab = (const Elf32_Sym*)(info->dlpi_addr + d->d_un.d_ptr);
        else if (d->d_tag == DT_STRTAB) strtab = (const char*)(info->dlpi_addr + d->d_un.d_ptr);
        else if (d->d_tag == DT_STRSZ) strsz = d->d_un.d_val;
    }

    if (!symtab || !strtab) {
        writeLog("ERROR: No se encontro symtab/strtab");
        return 1;
    }

    int count = 0;
    for (size_t offset = 1; offset < strsz; offset++) {
        if (strtab[offset - 1] == '\0') {
            const char* name = strtab + offset;
            if (strstr(name, "TileRenderer") != NULL &&
                (strstr(name, "tessellate") != NULL || strstr(name, "render") != NULL)) {
                writeLog(name);
                count++;
                if (count >= 40) break;
            }
        }
    }

    snprintf(buf, sizeof(buf), "Total simbolos TileRenderer listados: %d", count);
    writeLog(buf);
    return 1;
}

JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved) {
    remove("/sdcard/furniture_log.txt");
    writeLog("=== ESCANEANDO SIMBOLOS DE LIBMINECRAFTPE.SO ===");

    dlopen("libminecraftpe.so", RTLD_LAZY);
    dl_iterate_phdr(dump_symbols_cb, NULL);

    return JNI_VERSION_1_2;
}
