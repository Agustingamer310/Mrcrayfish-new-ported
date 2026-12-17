/**
 * Script ModPE auxiliar para furniture-native.
 *
 * El inventario creativo se llena con una funcion interna NO exportada de
 * libminecraftpe.so, asi que los muebles nativos no aparecen en el. Con este
 * script, escribe  /furniture  en el chat para recibir 64 de cada mueble.
 * (Activalo junto al .so en BlockLauncher > Administrar scripts ModPE.)
 */
var FURNITURE_IDS = [243, 242, 241, 240, 239, 238, 237, 236, 235, 234, 233, 232];

function procCmd(cmd) {
    if (cmd.trim().toLowerCase() === "furniture") {
        for (var i = 0; i < FURNITURE_IDS.length; i++) {
            Player.addItemInventory(FURNITURE_IDS[i], 64, 0);
        }
        clientMessage("Muebles agregados al inventario.");
    }
}

function newLevel() {
    clientMessage("Furniture Native: escribe /furniture para recibir los muebles.");
}
