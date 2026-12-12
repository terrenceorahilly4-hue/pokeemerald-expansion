BOND_CiaransHouse_1F_EventScript_Mum::
	lock
	faceplayer
	goto_if_set FLAG_BOND_GOT_CAMPING_GEAR, BOND_CiaransHouse_1F_EventScript_MumAfter
	goto_if_set FLAG_BOND_GOT_ROCKRUFF, BOND_CiaransHouse_1F_EventScript_MumGiveGear
	msgbox BOND_CiaransHouse_1F_Text_MumNormal, MSGBOX_DEFAULT
	release
	end

BOND_CiaransHouse_1F_EventScript_MumGiveGear::
	msgbox BOND_CiaransHouse_1F_Text_MumSeesRockruff, MSGBOX_DEFAULT
	giveitem ITEM_CAMPING_GEAR
	msgbox BOND_CiaransHouse_1F_Text_MumGivesGear, MSGBOX_DEFAULT
	setflag FLAG_BOND_GOT_CAMPING_GEAR
	setvar VAR_RINNUA_TOWN_STATE, 2
	setflag FLAG_HIDE_BOND_RINNUA_ROADBLOCK
	msgbox BOND_CiaransHouse_1F_Text_MumGoodbye, MSGBOX_DEFAULT
	release
	end

BOND_CiaransHouse_1F_EventScript_MumAfter::
	msgbox BOND_CiaransHouse_1F_Text_MumAfter, MSGBOX_DEFAULT
	release
	end

BOND_CiaransHouse_1F_Text_MumNormal:
	.string "Mam: Be careful out there,\n"
	.string "Ciarán. The wind is sharp today.$"

BOND_CiaransHouse_1F_Text_MumSeesRockruff:
	.string "Mam: Oh! And who is this?\p"
	.string "A Rockruff... it chose you?\n"
	.string "Just like your father's first partner.$"

BOND_CiaransHouse_1F_Text_MumGivesGear:
	.string "Mam: Here. Take your father's old\n"
	.string "Camping Gear and his Pokédex.\p"
	.string "I found a note he left for you\n"
	.string "inside the case.\p"
	.string "He went looking for the old stag.\n"
	.string "If you're going after him... use the\l"
	.string "Camping Gear to rest safely.\p"
	.string "The road north is clear now.\n"
	.string "Go on, then. Find your Da.$"

BOND_CiaransHouse_1F_Text_MumGoodbye:
	.string "Mam: I'll keep the kettle on.$"

BOND_CiaransHouse_1F_Text_MumAfter:
	.string "Mam: I'll keep the kettle on.\n"
	.string "Go find your Da.$"
