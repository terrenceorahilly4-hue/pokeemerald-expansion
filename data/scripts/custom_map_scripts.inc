.align 2
BOND_RinnuaTown_MapScripts::
.byte 0

.align 2
BOND_CiaransHouse_1F_MapScripts::
.byte 0

.align 2
BOND_CiaransHouse_2F_MapScripts::
.byte 0

.align 2
BOND_NeighboursHouse_1F_MapScripts::
.byte 0

.align 2
BOND_NeighboursHouse_2F_MapScripts::
.byte 0

.align 2
BOND_AnTineBheo_MapScripts::
.byte 0

.align 2
.byte 0

BondOfEire_EventScript_Mum::
lock
faceplayer
msgbox BondOfEire_Text_Mum, MSGBOX_DEFAULT
waitmessage
release
end

BondOfEire_Text_Mum:
.string "Ciarán, your father would be so proud.$"

BondOfEire_Campfire_EventScript_Campfire::
lock
faceplayer
setvar VAR_0x8004, 0
special EchoBond_Get
copyvar VAR_0x8000, VAR_RESULT
msgbox BondOfEire_Campfire_Text_BondLevel, MSGBOX_DEFAULT
waitmessage
setvar VAR_0x8004, 0
setvar VAR_0x8005, 5
special EchoBond_Increment
release
end

BondOfEire_Campfire_Text_BondLevel:
.string "The campfire crackles warmly.\nRockruff feels a little closer to you.$"

BOND_RinnuaTown_EventScript_Sign::
msgbox BOND_RinnuaTown_Text_Sign, MSGBOX_SIGN
end

BOND_RinnuaTown_Text_Sign:
.string "Rinnua Town\nWhere the cliffs meet the sea.$"

BOND_TestWarp_Campfire::
msgbox BOND_TestWarp_Campfire_Text, MSGBOX_YESNO
compare VAR_RESULT, NO
goto_if_eq BOND_TestWarp_Campfire_End
	giveitem ITEM_CAMPING_GEAR
warpsilent MAP_BOND_AN_TINE_BHEO, 0
waitstate
release
end

BOND_TestWarp_Campfire_End::
release
end

BOND_TestWarp_Campfire_Text:
.string "A thin trail of smoke rises\nfrom An Tine Bheo, the old\lcampfire clearing.\pGo there now?$"

BOND_Campfire_DebugScript::
lock
faceplayer
setvar VAR_0x8004, 0
special EchoBond_Get
msgbox BOND_Campfire_DebugText, MSGBOX_DEFAULT
waitmessage
release
end

BOND_Campfire_DebugText:
.string "Echo Bond system active.$"

BrendansHouse_1F_EventScript_Mum::
release
end

CableClub_EventScript_WirelessClubAttendant_Frlg::
release
end

CableClub_EventScript_DirectCornerAttendant_Frlg::
release
end



BOND_RinnuaTown_EventScript_HouseSign1::
msgbox BOND_RinnuaTown_Text_HouseSign1, MSGBOX_SIGN
end
.string "Ó Briain Residence\nEst. 1987.$"

BOND_RinnuaTown_EventScript_HouseSign2::
msgbox BOND_RinnuaTown_Text_HouseSign2, MSGBOX_SIGN
end
.string "Rinnua Community Board\lNotice: New Trainer\lregistration open at the Lab.$"

BOND_RinnuaTown_EventScript_HouseSign3::
msgbox BOND_RinnuaTown_Text_HouseSign3, MSGBOX_SIGN
end
.string "The Ó Murchadha family.\nMind the dog.$"

BOND_RinnuaTown_Text_HouseSign1:
.string "Ó Briain Residence\nEst. 1987.$"

BOND_RinnuaTown_Text_HouseSign2:
.string "Rinnua Community Board\lNotice: New Trainer\lregistration open at the Lab.$"

BOND_RinnuaTown_Text_HouseSign3:
.string "The Ó Murchadha family.\nMind the dog.$"

BOND_Movement_RoadBlocked_PlayerStepBack:
walk_down
step_end

BOND_Movement_RoadBlocked_StepForward:
walk_right
step_end

BOND_Movement_RoadBlocked_StepBack:
walk_left
step_end

BOND_RinnuaTown_Text_RoadBlocked:
.string "You’re not thinking of going out there\nalone, are you? The wild Pokémon\lon the north road have been restless.\lNo one’s allowed past without a partner.$"

BOND_RinnuaTown_EventScript_RoadBlockedDummy::
release
end

BOND_RinnuaTown_EventScript_LabSign::
msgbox BOND_RinnuaTown_Text_LabSign, MSGBOX_SIGN
end

BOND_RinnuaTown_Text_LabSign:
.string "Rinnua Town Research Lab\nClosed for renovations.$"

BOND_RinnuaTown_EventScript_WeatherNPC::
lock
faceplayer
msgbox BOND_RinnuaTown_Text_Weather, MSGBOX_DEFAULT
waitmessage
release
end

BOND_RinnuaTown_Text_Weather:
.string "That sea breeze never gets old.\nYou can taste the salt on your\plips long after you leave this town.$"

BOND_RinnuaTown_EventScript_BondHintNPC::
lock
faceplayer
msgbox BOND_RinnuaTown_Text_BondHint, MSGBOX_DEFAULT
waitmessage
release
end

BOND_RinnuaTown_Text_BondHint:
.string "The old ones say Pokémon can feel\nwhat you feel. Not like reading\lyour mind -- more like knowing\lyour heart.$"


.section script_data, "aw", %progbits
.align 2
compare VAR_RESULT, NO
waitmessage
waitbuttonpress
	closemessage
warp MAP_BOND_CLIFF, 255, 10, 8
waitstate
releaseall
end

waitmessage
waitbuttonpress
	closemessage
releaseall
end

.section script_data, "aw", %progbits
.align 2

BOND_Ballyduff_MapScripts::
	.byte 0

BOND_PortCeol_MapScripts::
	.byte 0

BOND_Dunrock_MapScripts::
	.byte 0

BOND_Cahermoth_MapScripts::
	.byte 0

BOND_Mallowdale_MapScripts::
	.byte 0

BOND_RinnuaTown_EventScript_RoadBlockedTrigger::
        lockall
        goto_if_eq VAR_RINNUA_TOWN_STATE, 1, BOND_RinnuaTown_EventScript_TriggerGoHome
        msgbox BOND_RinnuaTown_Text_RoadblockedNoPartner, MSGBOX_DEFAULT
        applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
        waitmovement 0
        releaseall
        end

BOND_RinnuaTown_EventScript_TriggerGoHome::
        msgbox BOND_RinnuaTown_Text_RoadblockedGoHome, MSGBOX_DEFAULT
        applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
        waitmovement 0
        releaseall
        end

BOND_RinnuaTown_Text_RoadblockedNoPartner:
        .string "Whoa there! The north trail is\n"
        .string "dangerous. You can't go up there\l"
        .string "without a partner Pokémon.$"

BOND_RinnuaTown_Text_RoadblockedGoHome:
        .string "You've got a partner now, but you\n"
        .string "look like you've seen a ghost.\p"
        .string "Go home and tell your Mam first.$"
