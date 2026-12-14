import re

with open("src/pokenav_conditions.c", "r") as f:
    content = f.read()

# 1. Increase the buffer size from 24 to 48
old_buf = "u8 locationText[CONDITION_MONS_LOADED][24];"
new_buf = "u8 locationText[CONDITION_MONS_LOADED][48];"
assert content.count(old_buf) == 1, f"Expected 1 buffer, found {content.count(old_buf)}"
content = content.replace(old_buf, new_buf, 1)

# 2. Replace the bond display block
old_block = (
"        if (boxId == TOTAL_BOXES_COUNT)\n"
"        {\n"
"            static const u8 sText_Bond[] = _(\"Bond: \");\n"
"            u8 *txt = &menu->locationText[loadId][i];\n"
"            // FIXED: Use 'i' (the party slot index) instead of the Species ID\n"
"            u8 bondVal = GetEchoBondValue(i);\n"
"            txt = StringCopy(txt, sText_Bond);\n"
"            ConvertIntToDecimalStringN(txt, bondVal, STR_CONV_MODE_LEFT_ALIGN, 3);\n"
"        }\n"
"        else\n"
"        {\n"
"            CopyStringLeftAlignedToConditionData(&menu->locationText[loadId][i], GetBoxNamePtr(boxId), BOX_NAME_LENGTH);\n"
"        }"
)

new_block = (
"        if (boxId == TOTAL_BOXES_COUNT)\n"
"        {\n"
"            static const u8 sText_Bond[] = _(\"Bond: \");\n"
"            u8 *txt = &menu->locationText[loadId][i];\n"
"            u8 bondVal = GetEchoBondValue(listId);\n"
"            txt = StringCopy(txt, sText_Bond);\n"
"            txt = ConvertIntToDecimalStringN(txt, bondVal, STR_CONV_MODE_LEFT_ALIGN, 3);\n"
"            const u8 *tierText;\n"
"            if (bondVal >= 100) tierText = _(\" - MAX\");\n"
"            else if (bondVal >= 75) tierText = _(\" - Deep trust\");\n"
"            else if (bondVal >= 50) tierText = _(\" - Feels close\");\n"
"            else if (bondVal >= 25) tierText = _(\" - Warming up\");\n"
"            else tierText = _(\" - Wary\");\n"
"            StringCopy(txt, tierText);\n"
"        }\n"
"        else\n"
"        {\n"
"            CopyStringLeftAlignedToConditionData(&menu->locationText[loadId][i], GetBoxNamePtr(boxId), BOX_NAME_LENGTH);\n"
"        }"
)

assert content.count(old_block) == 1, f"Expected 1 bond block, found {content.count(old_block)}"
content = content.replace(old_block, new_block, 1)

with open("src/pokenav_conditions.c", "w") as f:
    f.write(content)
print("SUCCESS: Pokenav tiered Echo Bond text injected!")
