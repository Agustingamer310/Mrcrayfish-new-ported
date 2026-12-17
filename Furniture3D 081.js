/**
 * Complemento ModPE para el Addon Nativo C++ (MCPE 0.8.1 / BL 1.6.11)
 * Usa renderType = 100 para activar los modelos 3D del Addon .apk
 */
var itemDataInfo = [];

var oak = ["planks", 0], spruce = ["planks", 1], birch = ["planks", 2], jungle = ["planks", 3];
var white = ["wool", 0], green = ["wool", 13], brown = ["wool", 12], red = ["wool", 14], black = ["wool", 15];
var cob = ["cobblestone", 0], ironb = ["iron_block", 0];
var leaves_1 = ["leaves", 0], leaves_2 = ["leaves", 1], leaves_3 = ["leaves", 2], leaves_4 = ["leaves", 3];

Block.defineBlock(243, "Wooden Chair", [oak, oak, oak, oak, oak, oak], 0, false, 100);
Block.defineBlock(242, "Wooden Table", [oak, oak, oak, oak, oak, oak], 0, false, 100);
Block.defineBlock(241, "Wooden Coffee Table", [oak, oak, oak, oak, oak, oak], 0, false, 100);
Block.defineBlock(240, "Stone Chair", [cob, cob, cob, cob, cob, cob], 1, false, 100);
Block.defineBlock(239, "Stone Table", [cob, cob, cob, cob, cob, cob], 1, false, 100);
Block.defineBlock(238, "Stone Coffee Table", [cob, cob, cob, cob, cob, cob], 1, false, 100);
Block.defineBlock(237, "Cabinet", [birch, birch, spruce, birch, birch, birch], 0, false, 0);
Block.defineBlock(236, "Bedside Cabinet", [birch, birch, spruce, birch, birch, birch], 0, false, 0);
Block.defineBlock(235, "White Couch", [white, white, white, white, white, white], 0, false, 100);
Block.defineBlock(234, "Green Couch", [green, green, green, green, green, green], 0, false, 100);
Block.defineBlock(233, "Brown Couch", [brown, brown, brown, brown, brown, brown], 0, false, 100);
Block.defineBlock(232, "Red Couch", [red, red, red, red, red, red], 0, false, 100);
Block.defineBlock(231, "Black Couch", [black, black, black, black, black, black], 0, false, 100);
Block.defineBlock(230, "Lamp", [white, white, white, white, white, white], 0, false, 100);
Block.defineBlock(229, "Oven", [ironb, ironb, cob, ironb, ironb, ironb], 0, false, 0);
Block.defineBlock(228, "Oven Rangehood", [ironb, ironb, ironb, ironb, ironb, ironb], 0, false, 100);
Block.defineBlock(227, "Oak Hedge", [leaves_1, leaves_1, leaves_1, leaves_1, leaves_1, leaves_1], 0, false, 0);
Block.defineBlock(226, "Spruce Hedge", [leaves_2, leaves_2, leaves_2, leaves_2, leaves_2, leaves_2], 0, false, 0);
Block.defineBlock(225, "Birch Hedge", [leaves_3, leaves_3, leaves_3, leaves_3, leaves_3, leaves_3], 0, false, 0);
Block.defineBlock(224, "Jungle Hedge", [leaves_4, leaves_4, leaves_4, leaves_4, leaves_4, leaves_4], 0, false, 0);

Block.setShape(227, 0.18, 0.0, 0.18, 0.82, 1.0, 0.82);
Block.setShape(226, 0.18, 0.0, 0.18, 0.82, 1.0, 0.82);
Block.setShape(225, 0.18, 0.0, 0.18, 0.82, 1.0, 0.82);
Block.setShape(224, 0.18, 0.0, 0.18, 0.82, 1.0, 0.82);

Block.setLightLevel(230, 15);
Block.setLightLevel(228, 12);

function reg(id, name, tex, bId) {
	ModPE.setItem(id, tex, 0, name);
	itemDataInfo.push({itemId: id, blockId: bId});
	Item.addCraftRecipe(id, 1, 0, [3, 1, 0]);
}

reg(511, "Wooden Chair", "stick", 243);
reg(510, "Wooden Table", "bowl", 242);
reg(509, "Wooden Coffee Table", "bowl", 241);
reg(508, "Stone Chair", "flint", 240);
reg(507, "Stone Table", "flint", 239);
reg(506, "Stone Coffee Table", "flint", 238);
reg(505, "Cabinet", "chest", 237);
reg(504, "Bedside Cabinet", "chest", 236);
reg(503, "White Couch", "bed", 235);
reg(502, "Green Couch", "bed", 234);
reg(501, "Brown Couch", "bed", 233);
reg(500, "Red Couch", "bed", 232);
reg(499, "Black Couch", "bed", 231);
reg(498, "Lamp", "torch", 230);
reg(497, "Oven", "furnace", 229);
reg(496, "Oven Rangehood", "iron_ingot", 228);
reg(495, "Oak Hedge", "sapling", 227);
reg(494, "Spruce Hedge", "sapling", 226);
reg(493, "Birch Hedge", "sapling", 225);
reg(492, "Jungle Hedge", "sapling", 224);

function newLevel() {
	clientMessage("§a[Furniture 3D C++] Usa §e/muebles §ao §e/muebles2");
}

function procCmd(cmd) {
	var c = cmd.toLowerCase();
	if (c == "muebles") {
		for (var i = 0; i < 10; i++) addItemInventory(itemDataInfo[i].itemId, 1, 0);
	} else if (c == "muebles2") {
		for (var i = 10; i < itemDataInfo.length; i++) addItemInventory(itemDataInfo[i].itemId, 1, 0);
	}
}

function useItem(x, y, z, itemId, blockId, side) {
	var yaw = getYaw(getPlayerEnt());
	var rot = Math.floor(((yaw * 4) / 360) + 0.5) & 3;
	var dx = 0, dy = 0, dz = 0;

	if (getTile(x, y, z) != 78) {
		if (side == 0) dy = -1;
		else if (side == 1) dy = 1;
		else if (side == 2) dz = -1;
		else if (side == 3) dz = 1;
		else if (side == 4) dx = -1;
		else if (side == 5) dx = 1;
	}

	for (var i = 0; i < itemDataInfo.length; i++) {
		if (itemDataInfo[i].itemId == itemId) {
			Level.setTile(x + dx, y + dy, z + dz, itemDataInfo[i].blockId, rot);
			break;
		}
	}
}
