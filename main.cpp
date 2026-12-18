#include <jni.h>
#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>

struct Tile {
    void** vtable;
    int id;
    float minX, minY, minZ, maxX, maxY, maxZ;
    char filler[96];
};

struct TileRenderer {
    void* levelSource;
    int overrideTexture;
    bool mirrorTexture;
    bool renderAllFaces;
};

struct LevelSource {
    void** vtable;
};

static bool (*TileRenderer_tessellateBlockInWorld)(TileRenderer*, Tile*, int, int, int) = NULL;
static bool (*orig_tessellateInWorld)(TileRenderer*, Tile*, int, int, int) = NULL;
static Tile** Tile_tiles = NULL;

static void writeLog(const char* msg) {
    FILE* f = fopen("/sdcard/furniture_log.txt", "a");
    if (f) {
        fprintf(f, "%s\n", msg);
        fclose(f);
    }
}

static void* findSymbol(void* handle, const char** names, int count) {
    for (int i = 0; i < count; i++) {
        void* sym = dlsym(handle, names[i]);
        if (sym) {
            char buf[256];
            snprintf(buf, sizeof(buf), "   -> Encontrado: %s (%p)", names[i], sym);
            writeLog(buf);
            return sym;
        }
    }
    return NULL;
}

static void setTileBounds(Tile* tile, float minX, float minY, float minZ, float maxX, float maxY, float maxZ) {
    tile->minX = minX; tile->minY = minY; tile->minZ = minZ;
    tile->maxX = maxX; tile->maxY = maxY; tile->maxZ = maxZ;
}

static int getRealBlockId(Tile* tile) {
    if (!tile) return 0;
    if (tile->id >= 224 && tile->id <= 243) return tile->id;
    if (Tile_tiles != NULL) {
        for (int id = 224; id <= 243; id++) {
            if (Tile_tiles[id] == tile) return id;
        }
    }
    return 0;
}

static void renderBox(TileRenderer* renderer, Tile* tile, int x, int y, int z,
                      float minX, float minY, float minZ, float maxX, float maxY, float maxZ) {
    setTileBounds(tile, minX, minY, minZ, maxX, maxY, maxZ);
    TileRenderer_tessellateBlockInWorld(renderer, tile, x, y, z);
}

static void renderRotatedBox(TileRenderer* renderer, Tile* tile, int x, int y, int z, int dir,
                             float minX, float minY, float minZ, float maxX, float maxY, float maxZ) {
    float x1 = minX, z1 = minZ, x2 = maxX, z2 = maxZ;
    if (dir == 1) {
        x1 = 1.0f - maxX; x2 = 1.0f - minX;
        z1 = 1.0f - maxZ; z2 = 1.0f - minZ;
    } else if (dir == 2) {
        x1 = minZ; x2 = maxZ;
        z1 = 1.0f - maxX; z2 = 1.0f - minX;
    } else if (dir == 3) {
        x1 = 1.0f - maxZ; x2 = 1.0f - minZ;
        z1 = minX; z2 = maxX;
    }
    renderBox(renderer, tile, x, y, z, x1, minY, z1, x2, maxY, z2);
}

static bool hook_tessellateInWorld(TileRenderer* renderer, Tile* tile, int x, int y, int z) {
    int blockId = getRealBlockId(tile);

    if (blockId >= 224 && blockId <= 243) {
        int meta = 0;
        if (renderer->levelSource != NULL) {
            LevelSource* src = (LevelSource*)renderer->levelSource;
            typedef int (*GetDataFn)(LevelSource*, int, int, int);
            GetDataFn getData = (GetDataFn)(src->vtable[2]);
            meta = getData(src, x, y, z) & 3;
        }

        if (blockId == 243 || blockId == 240) {
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.1f, 0.0f, 0.1f, 0.2f, 0.5f, 0.2f);
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.8f, 0.0f, 0.1f, 0.9f, 0.5f, 0.2f);
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.1f, 0.0f, 0.8f, 0.2f, 0.5f, 0.9f);
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.8f, 0.0f, 0.8f, 0.9f, 0.5f, 0.9f);
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.1f, 0.5f, 0.1f, 0.9f, 0.6f, 0.9f);
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.1f, 0.6f, 0.8f, 0.9f, 1.2f, 0.9f);
            setTileBounds(tile, 0.1f, 0.0f, 0.1f, 0.9f, 1.0f, 0.9f);
            return true;
        }
        if (blockId == 242 || blockId == 239) {
            renderBox(renderer, tile, x, y, z, 0.125f, 0.0f, 0.125f, 0.875f, 0.125f, 0.875f);
            renderBox(renderer, tile, x, y, z, 0.375f, 0.125f, 0.375f, 0.625f, 0.875f, 0.625f);
            renderBox(renderer, tile, x, y, z, 0.0f, 0.875f, 0.0f, 1.0f, 1.0f, 1.0f);
            setTileBounds(tile, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
            return true;
        }
        if (blockId == 241 || blockId == 238) {
            renderBox(renderer, tile, x, y, z, 0.0f, 0.0f, 0.0f, 0.15f, 0.4f, 0.15f);
            renderBox(renderer, tile, x, y, z, 0.85f, 0.0f, 0.0f, 1.0f, 0.4f, 0.15f);
            renderBox(renderer, tile, x, y, z, 0.0f, 0.0f, 0.85f, 0.15f, 0.4f, 1.0f);
            renderBox(renderer, tile, x, y, z, 0.85f, 0.0f, 0.85f, 1.0f, 0.4f, 1.0f);
            renderBox(renderer, tile, x, y, z, 0.0f, 0.4f, 0.0f, 1.0f, 0.5f, 1.0f);
            setTileBounds(tile, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 1.0f);
            return true;
        }
        if (blockId >= 231 && blockId <= 235) {
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.0f, 0.0f, 0.0f, 1.0f, 0.5f, 1.0f);
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.0f, 0.5f, 0.75f, 1.0f, 1.0f, 1.0f);
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.0f, 0.5f, 0.0f, 0.2f, 0.75f, 0.75f);
            renderRotatedBox(renderer, tile, x, y, z, meta, 0.8f, 0.5f, 0.0f, 1.0f, 0.75f, 0.75f);
            setTileBounds(tile, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
            return true;
        }
        if (blockId == 230) {
            renderBox(renderer, tile, x, y, z, 0.3f, 0.0f, 0.3f, 0.7f, 0.1f, 0.7f);
            renderBox(renderer, tile, x, y, z, 0.43f, 0.1f, 0.43f, 0.57f, 0.5f, 0.57f);
            renderBox(renderer, tile, x, y, z, 0.2f, 0.5f, 0.2f, 0.8f, 0.95f, 0.8f);
            setTileBounds(tile, 0.2f, 0.0f, 0.2f, 0.8f, 0.95f, 0.8f);
            return true;
        }
        if (blockId == 228) {
            renderBox(renderer, tile, x, y, z, 0.0f, 0.0f, 0.0f, 1.0f, 0.3f, 1.0f);
            renderBox(renderer, tile, x, y, z, 0.3f, 0.3f, 0.3f, 0.7f, 1.0f, 0.7f);
            setTileBounds(tile, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f);
            return true;
        }
    }

    return orig_tessellateInWorld(renderer, tile, x, y, z);
}

JNIEXPORT jint JNI_OnLoad(JavaVM* vm, void* reserved) {
    remove("/sdcard/furniture_log.txt");
    writeLog("1. JNI_OnLoad iniciado!");

    void* handle = dlopen("libminecraftpe.so", RTLD_LAZY);
    if (!handle) {
        writeLog("ERROR: No se abrio libminecraftpe.so");
        return JNI_VERSION_1_2;
    }

    Tile_tiles = (Tile**)dlsym(handle, "_ZN4Tile5tilesE");

    const char* tessInWorldCandidates[] = {
        "_ZN12TileRenderer17tessellateInWorldEP4Tileiiib",
        "_ZN12TileRenderer17tessellateInWorldEP4Tileiii",
        "_ZN12TileRenderer17tessellateInWorldEP4Tileiiii",
        "_ZN12TileRenderer17tessellateInWorldER4Tileiii"
    };

    const char* tessBlockCandidates[] = {
        "_ZN12TileRenderer21tessellateBlockInWorldEP4Tileiii",
        "_ZN12TileRenderer21tessellateBlockInWorldEP4Tileiiii",
        "_ZN12TileRenderer21tessellateBlockInWorldEP4Tileiiib",
        "_ZN12TileRenderer21tessellateBlockInWorldER4Tileiii"
    };

    void* tessellateAddr = findSymbol(handle, tessInWorldCandidates, 4);
    TileRenderer_tessellateBlockInWorld = (bool (*)(TileRenderer*, Tile*, int, int, int))
        findSymbol(handle, tessBlockCandidates, 4);

    char buf[256];
    snprintf(buf, sizeof(buf), "2. Simbolos -> tiles:%p | tessInWorld:%p | tessBlock:%p",
             Tile_tiles, tessellateAddr, TileRenderer_tessellateBlockInWorld);
    writeLog(buf);

    void (*hookFn)(void*, void*, void**) = NULL;
    const char* libs[] = {
        "libmcpelauncher_tinysubstrate.so",
        "libmcpelauncher.so",
        "libsubstrate.so"
    };

    for (int i = 0; i < 3 && !hookFn; i++) {
        void* h = dlopen(libs[i], RTLD_LAZY);
        if (h) hookFn = (void (*)(void*, void*, void**))dlsym(h, "MSHookFunction");
    }
    if (!hookFn) hookFn = (void (*)(void*, void*, void**))dlsym(RTLD_DEFAULT, "MSHookFunction");

    snprintf(buf, sizeof(buf), "3. HookFn: %p", hookFn);
    writeLog(buf);

    if (hookFn && tessellateAddr && TileRenderer_tessellateBlockInWorld) {
        hookFn(tessellateAddr, (void*)&hook_tessellateInWorld, (void**)&orig_tessellateInWorld);
        writeLog("4. EXITO: Hook instalado correctamente!");
    } else {
        writeLog("4. FALLO: Algun puntero salio 0x0");
    }

    return JNI_VERSION_1_2;
}
