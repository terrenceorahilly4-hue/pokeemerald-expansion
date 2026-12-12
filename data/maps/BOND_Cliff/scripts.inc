BOND_Cliff_MapScripts::
	.byte 0

BOND_Cliff_EventScript_Rockruff::
	lock
	faceplayer
	playmoncry SPECIES_ROCKRUFF, CRY_MODE_ENCOUNTER
	msgbox BOND_Cliff_Text_EncounterThesis, MSGBOX_DEFAULT
	waitmoncry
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
	setvar VAR_BOND_CLIFF_STATE, 1
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_SYS_POKEDEX_GET
	setflag FLAG_HIDE_BOND_CLIFF_ROCKRUFF
	removeobject 1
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
	.string "Rockruff steps forward on the windy cliff.\n"
	.string "No cage. No battle. Pure trust.$"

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
