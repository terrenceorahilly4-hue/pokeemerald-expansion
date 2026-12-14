BOND_Cliff_MapScripts::
	.byte 0

BOND_Cliff_EventScript_Rockruff::
	lock
	faceplayer
	playmoncry SPECIES_ROCKRUFF, CRY_MODE_ENCOUNTER
	msgbox BOND_Cliff_Text_EncounterThesis, MSGBOX_DEFAULT
	waitmoncry
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_SYS_NATIONAL_DEX
	givemon SPECIES_ROCKRUFF, 5
        special Special_UpdateFollower
	special Special_SetLeadBondTo60
	setvar VAR_0x8004, 0
	special EchoBond_Get
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox BOND_Cliff_Text_RockruffBond, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	msgbox BOND_Cliff_Text_ObtainedRockruff, MSGBOX_DEFAULT
	waitfanfare
	setvar VAR_ECHO_BOND_LEVEL, 60
	setvar VAR_RINNUA_TOWN_STATE, 1  // <--- CHANGED THIS to 1
	setflag FLAG_BOND_GOT_ROCKRUFF   // <--- ADDED THIS
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_HIDE_BOND_CLIFF_ROCKRUFF
	removeobject 1
	msgbox BOND_Cliff_Text_GoHome, MSGBOX_DEFAULT // <--- ADDED THIS
	release
	end
BOND_Cliff_EventScript_BondUp::
	lock
	faceplayer
	msgbox BOND_Cliff_Text_BondUp, MSGBOX_DEFAULT
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 10
	special EchoBond_Increment
	special EchoBond_Get
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox BOND_Cliff_Text_RockruffBond, MSGBOX_DEFAULT
	release
	end

BOND_Cliff_EventScript_PartyFull::
	msgbox BOND_Cliff_Text_PartyFull, MSGBOX_DEFAULT
	release
	end

BOND_Cliff_EventScript_Sliabhan::
	msgbox BOND_Cliff_Text_Sliabhan, MSGBOX_NPC
	end

BOND_Cliff_Text_EncounterThesis:
	.string "The wild Rockruff watches you\n"
	.string "from the edge of the sea cliff.\p"
	.string "It doesn't bare its teeth or run.\n"
	.string "It just studies you in the wind.\p"
	.string "You don't reach for a Poké Ball.\n"
	.string "You crouch and hold out a hand.\p"
	.string "After a quiet heartbeat, Rockruff\n"
	.string "steps up and nudges your palm.$"

BOND_Cliff_Text_ObtainedRockruff:
	.string "Rockruff joined your team!$"

BOND_Cliff_Text_PartyFull:
	.string "You have no room for Rockruff...$"

BOND_Cliff_Text_Sliabhan:
	.string "The ancient stone guardian stirs.$"

BOND_Cliff_Text_RockruffBond:
	.string "Rockruff's Echo Bond is {STR_VAR_1}!$"

BOND_Cliff_Text_BondUp:
	.string "You spend some time bonding with Rockruff.\n"
	.string "Its trust in you grows!$"

BOND_Cliff_Text_GoHome:
	.string "Rockruff looks up at you.\n"
	.string "You should head home and tell Mam.$"
