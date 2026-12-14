import os
import json
import struct
import shutil

# --- 1. Fix Rockruff's Pokédex ---
with open("data/maps/BOND_Cliff/scripts.inc", "r") as f:
    cliff = f.read()

# Add setflag FLAG_SYS_POKEDEX_GET right after FLAG_SYS_POKEMON_GET
old_flag = "        setflag FLAG_SYS_POKEMON_GET\n"
new_flag = "        setflag FLAG_SYS_POKEMON_GET\n        setflag FLAG_SYS_POKEDEX_GET\n"
assert cliff.count(old_flag) == 1, f"Expected 1 flag, found {cliff.count(old_flag)}"
cliff = cliff.replace(old_flag, new_flag, 1)

with open("data/maps/BOND_Cliff/scripts.inc", "w") as f:
    f.write(cliff)
print("SUCCESS: Rockruff Pokédex flag fixed!")

# --- 2. Fix PokéNav Text (Draw directly in GFX) ---
with open("src/pokenav_conditions_gfx.c", "r") as f:
    gfx = f.read()

# Replace the case 2 block to draw the bond text directly
old_gfx_block = (
    "    case 2:\n"
    "        if (GetConditionGraphCurrentListIndex() != GetMonListCount() - 1 || IsConditionMenuSearchMode() == TRUE)\n"
    "        {\n"
    "            str = GetConditionMonLocationText(bufferIndex);\n"
    "            AddTextPrinterParameterized(menu->nameGenderWindowId, FONT_NORMAL, str, 0, 17, 0, NULL);\n"
    "        }\n"
    "        if (IsConditionMenuSearchMode() == TRUE)\n"
    "        {\n"
    "            u32 i = 0;"
)

new_gfx_block = (
    "    case 2:\n"
    "        if (IsConditionMenuSearchMode() == FALSE)\n"
    "        {\n"
    "            // Draw Echo Bond directly from the party slot\n"
    "            u8 bondVal = GetEchoBondValue(bufferIndex);\n"
    "            u8 *txt = gStringVar4;\n"
    "            txt = StringCopy(txt, _(\"Bond: \"));\n"
    "            txt = ConvertIntToDecimalStringN(txt, bondVal, STR_CONV_MODE_LEFT_ALIGN, 3);\n"
    "            const u8 *tierText;\n"
    "            if (bondVal >= 100) tierText = _(\" - MAX\");\n"
    "            else if (bondVal >= 75) tierText = _(\" - Deep trust\");\n"
    "            else if (bondVal >= 50) tierText = _(\" - Feels close\");\n"
    "            else if (bondVal >= 25) tierText = _(\" - Warming up\");\n"
    "            else tierText = _(\" - Wary\");\n"
    "            StringCopy(txt, tierText);\n"
    "            AddTextPrinterParameterized(menu->nameGenderWindowId, FONT_NORMAL, gStringVar4, 0, 17, 0, NULL);\n"
    "        }\n"
    "        if (IsConditionMenuSearchMode() == TRUE)\n"
    "        {\n"
    "            u32 i = 0;"
)

assert gfx.count(old_gfx_block) == 1, f"Expected 1 gfx block, found {gfx.count(old_gfx_block)}"
gfx = gfx.replace(old_gfx_block, new_gfx_block, 1)

with open("src/pokenav_conditions_gfx.c", "w") as f:
    f.write(gfx)
print("SUCCESS: PokéNav GFX directly draws Echo Bond!")

# --- 3. Build the Custom 12x9 Irish Cottage ---
# Verified gTileset_GenericBuilding tiles
def blk(tile, col=0, elev=3):
    return ((elev & 0xF) << 12) | ((col & 0x3) << 10) | (tile & 0x3FF)

# 12x9 layout. Door at (5,8) and (6,8). Stairs at (8,2).
map_1f = [
    # Row 0 (Top Wall + Fireplace)
    blk(0x2E3,1,0), blk(0x2E3,1,0), blk(0x2BE,1,0), blk(0x2BF,1,0), blk(0x2E4,1,0), blk(0x2E3,1,0), blk(0x2E4,1,0), blk(0x2E3,1,0), blk(0x2E3,1,0), blk(0x2E4,1,0), blk(0x2E3,1,0), blk(0x2E3,1,0),
    # Row 1
    blk(0x2EB,1,0), blk(0x2EB,1,0), blk(0x2C6,1,0), blk(0x2C7,1,0), blk(0x2EC,1,0), blk(0x2EB,1,0), blk(0x2EC,1,0), blk(0x2EB,1,0), blk(0x2EB,1,0), blk(0x2EC,1,0), blk(0x2EB,1,0), blk(0x2EB,1,0),
    # Row 2
    blk(0x2F3,0,3), blk(0x229,0,3), blk(0x2CE,0,3), blk(0x2CF,0,3), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x208,0,3), blk(0x209,0,3), blk(0x229,0,3), blk(0x2F3,0,3),
    # Row 3
    blk(0x2F3,0,3), blk(0x229,0,3), blk(0x24E,1,0), blk(0x24F,1,0), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x2F3,0,3),
    # Row 4
    blk(0x2F3,0,3), blk(0x229,0,3), blk(0x256,1,0), blk(0x257,1,0), blk(0x2F4,0,3), blk(0x244,0,3), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x2F3,0,3),
    # Row 5
    blk(0x2F3,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x2F3,0,3),
    # Row 6
    blk(0x221,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x229,0,3), blk(0x221,0,3),
    # Row 7
    blk(0x221,0,3), blk(0x318,0,3), blk(0x318,0,3), blk(0x318,0,3), blk(0x2F4,0,3), blk(0x229,0,3), blk(0x2F4,0,3), blk(0x318,0,3), blk(0x318,0,3), blk(0x318,0,3), blk(0x318,0,3), blk(0x221,0,3),
    # Row 8 (Bottom Wall + Door at 5,8 and 6,8)
    blk(0x323,0,3), blk(0x31B,0,3), blk(0x31B,0,3), blk(0x31B,0,3), blk(0x31B,0,3), blk(0x210,0,0), blk(0x211,0,0), blk(0x31B,0,3), blk(0x31B,0,3), blk(0x31B,0,3), blk(0x31B,0,3), blk(0x320,0,3)
]

os.makedirs("data/layouts/BOND_CiaransHouse_1F", exist_ok=True)
shutil.copy("data/layouts/Route104_MrBrineysHouse/border.bin", "data/layouts/BOND_CiaransHouse_1F/border.bin")
with open("data/layouts/BOND_CiaransHouse_1F/map.bin", "wb") as f:
    f.write(struct.pack("<108H", *map_1f))

# 12x8 layout for 2F. Stairs at (7,1).
map_2f = [
    blk(0x0205,1,0), blk(0x0205,1,0), blk(0x0205,1,0), blk(0x0206,1,0), blk(0x0205,1,0), blk(0x0205,1,0), blk(0x0206,1,0), blk(0x0205,1,0), blk(0x026E,1,0), blk(0x026F,1,0), blk(0x0205,1,0), blk(0x0205,1,0),
    blk(0x0268,1,0), blk(0x0269,1,0), blk(0x020D,1,0), blk(0x020E,1,0), blk(0x020D,1,0), blk(0x020D,1,0), blk(0x020E,1,0), blk(0x0208,1,0), blk(0x0209,1,0), blk(0x0277,1,0), blk(0x020D,1,0), blk(0x020D,1,0),
    blk(0x0270,0,3), blk(0x0271,0,3), blk(0x0224,0,3), blk(0x0224,0,3), blk(0x0224,0,3), blk(0x0224,0,3), blk(0x0224,0,3), blk(0x0224,0,3), blk(0x027E,0,3), blk(0x027F,0,3), blk(0x0224,0,3), blk(0x0224,0,3),
    blk(0x025A,1,3), blk(0x025B,1,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x022C,0,3), blk(0x0223,0,3), blk(0x0223,0,3),
    blk(0x0262,1,3), blk(0x0263,1,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x024C,1,0), blk(0x024D,1,0), blk(0x0223,0,3), blk(0x0223,0,3),
    blk(0x0239,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x022B,0,3), blk(0x0254,1,0), blk(0x0255,1,0), blk(0x0223,0,3), blk(0x0223,0,3),
    blk(0x0239,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3),
    blk(0x0239,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3), blk(0x0223,0,3)
]

os.makedirs("data/layouts/BOND_CiaransHouse_2F", exist_ok=True)
shutil.copy("data/layouts/HouseWithBed/border.bin", "data/layouts/BOND_CiaransHouse_2F/border.bin")
with open("data/layouts/BOND_CiaransHouse_2F/map.bin", "wb") as f:
    f.write(struct.pack("<96H", *map_2f))

# Update layouts.json
with open("data/layouts/layouts.json", "r") as f:
    layouts = json.load(f)

# Remove old broken entries
layouts["layouts"] = [l for l in layouts["layouts"] if l["id"] not in ["LAYOUT_BOND_CIARANS_HOUSE_1F", "LAYOUT_BOND_CIARANS_HOUSE_2F"]]

layouts["layouts"].append({
    "id": "LAYOUT_BOND_CIARANS_HOUSE_1F",
    "name": "BOND_CiaransHouse_1F_Layout",
    "width": 12, "height": 9,
    "primary_tileset": "gTileset_Building",
    "secondary_tileset": "gTileset_GenericBuilding",
    "border_filepath": "data/layouts/BOND_CiaransHouse_1F/border.bin",
    "blockdata_filepath": "data/layouts/BOND_CiaransHouse_1F/map.bin",
    "layout_version": "emerald"
})
layouts["layouts"].append({
    "id": "LAYOUT_BOND_CIARANS_HOUSE_2F",
    "name": "BOND_CiaransHouse_2F_Layout",
    "width": 12, "height": 8,
    "primary_tileset": "gTileset_Building",
    "secondary_tileset": "gTileset_GenericBuilding",
    "border_filepath": "data/layouts/BOND_CiaransHouse_2F/border.bin",
    "blockdata_filepath": "data/layouts/BOND_CiaransHouse_2F/map.bin",
    "layout_version": "emerald"
})
with open("data/layouts/layouts.json", "w") as f:
    json.dump(layouts, f, indent=2)

# Update map.json files
for map_file, new_layout in [
    ("data/maps/BOND_CiaransHouse_1F/map.json", "LAYOUT_BOND_CIARANS_HOUSE_1F"),
    ("data/maps/BOND_CiaransHouse_2F/map.json", "LAYOUT_BOND_CIARANS_HOUSE_2F")
]:
    with open(map_file, "r") as f:
        mdata = json.load(f)
    mdata["layout"] = new_layout
    mdata["region_map_section"] = "MAPSEC_BOND_RINNUA_TOWN"
    # Update warps to match the new door at (5,8) and (6,8) and stairs at (7,1)
    if "1F" in map_file:
        # 1F warps: door at 5,8 and 6,8, stairs at 8,2
        for w in mdata["warp_events"]:
            if w["dest_map"] == "MAP_BOND_RINNUA_TOWN":
                if w["x"] == 9: w["x"] = 6
                if w["x"] == 8 and w["y"] == 8: w["x"] = 5
            elif w["dest_map"] == "MAP_BOND_CIARANS_HOUSE_2F":
                w["x"] = 8; w["y"] = 2
    with open(map_file, "w") as f:
        json.dump(mdata, f, indent=2)

print("SUCCESS: Custom Irish Cottage generated and warps updated!")
