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
	msgbox BOND_CiaransHouse_1F_Text_MumGivesGear, MSGBOX_DEFAULT
	giveitem ITEM_CAMPING_GEAR
	playfanfare MUS_OBTAIN_ITEM
	msgbox BOND_CiaransHouse_1F_Text_ReceivedPokedex, MSGBOX_DEFAULT
	waitfanfare
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_NATIONAL_DEX
	special SetUnlockedPokedexFlags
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
	.string "Mam: Morning, Ciarán.\n"
	.string "Mind the wind if you go by the cliff.\p"
	.string "They won't let anyone up the north\n"
	.string "trail without a partner Pokémon.$"

BOND_CiaransHouse_1F_Text_MumSeesRockruff:
	.string "Mam: ...Ciarán.\n"
	.string "Look who's standing beside you.\p"
	.string "Not a Poké Ball in sight--it just\n"
	.string "walked off the cliffs with you?\p"
	.string "Your Da spent years saying a real\n"
	.string "bond starts with choice, not force.\p"
	.string "Wait here a second, love.$"

BOND_CiaransHouse_1F_Text_MumGivesGear:
	.string "Mam: I kept this locked away since\n"
	.string "that parcel came eight months ago.\p"
	.string "No return address. Just your Da's\n"
	.string "pack, his Pokédex, and this note:\p"
	.string "'They've found Sliabhán's trail.\n"
	.string "They're using dark Poké Balls to\p"
	.string "shatter the bond and force\n"
	.string "Pokémon to obey.\p"
	.string "I went looking for the old stag--\n"
	.string "I won't let them cage it.'\p"
	.string "If you're going after him, take\n"
	.string "his old Camping Gear too.\p"
	.string "Make a fire when the mist drops,\n"
	.string "and look after your partner.$"

BOND_CiaransHouse_1F_Text_MumGoodbye:
	.string "Mam: The guard from the north gate\n"
	.string "stopped by a minute ago.\p"
	.string "He said strangers in dark coats\n"
	.string "were asking about your Da's notes\p"
	.string "just past Ballyduff Bog.\n"
	.string "The road north is open now.\p"
	.string "Don't go picking fights alone...\n"
	.string "and Ciarán? Bring your Da home.$"

BOND_CiaransHouse_1F_Text_MumAfter:
	.string "Mam: The kettle's always on if you\n"
	.string "need a rest. Mind the bog mist!$"

BOND_CiaransHouse_1F_Text_ReceivedPokedex:
	.string "{PLAYER} received Dad's Pokédex!$"
