#include <jni.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void writeLog(const char* msg) {
    FILE* f = fopen("/sdcard/furniture_log.txt", "a");
    if (f) {
        fprintf(f, "%s\n", msg);
        fclose(f);
    }
}

JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved) {
    remove("/sdcard/furniture_log.txt");
    writeLog("=== BUSCANDO SIMBOLOS DE TILERENDERER ===");

    void* handle = dlopen("libminecraftpe.so", RTLD_LAZY);
    if (!handle) {
        writeLog("ERROR: No se abrio libminecraftpe.so");
        return JNI_VERSION_1_2;
    }

    const char* candidates[] = {
        "_ZN12TileRenderer17tessellateInWorldEP4Tileiii",
        "_ZN12TileRenderer17tessellateInWorldEP4Tileiiib",
        "_ZN12TileRenderer17tessellateInWorldEP4Tileiiii",
        "_ZN12TileRenderer17tessellateInWorldER4Tileiii",
        "_ZN12TileRenderer21tessellateBlockInWorldEP4Tileiii",
        "_ZN12TileRenderer21tessellateBlockInWorldEP4Tileiiii",
        "_ZN12TileRenderer21tessellateBlockInWorldEP4Tileiiib",
        "_ZN12TileRenderer21tessellateBlockInWorldER4Tileiii",
        "_ZN12TileRenderer21tessellateBlockInWorldEP4Tileiiiii",
        "_ZN12TileRenderer20tesselateBlockInWorldEP4Tileiii",
        "_ZN12TileRenderer16tesselateInWorldEP4Tileiii",
        "_ZN12TileRenderer16tesselateInWorldEP4Tileiiib",
        "_ZN12TileRenderer19renderBlockInWorldEP4Tileiii",
        "_ZN12TileRenderer15renderInWorldEP4Tileiii",
        "_ZN12TileRenderer11renderBlockEP4Tileiii"
    };

    int count = sizeof(candidates) / sizeof(candidates[0]);
    for (int i = 0; i < count; i++) {
        void* sym = dlsym(handle, candidates[i]);
        char buf[256];
        snprintf(buf, sizeof(buf), "%s -> %p", candidates[i], sym);
        writeLog(buf);
    }

    return JNI_VERSION_1_2;
}
