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
	msgbox BondOfEire_Campfire_Text_WarmFire, MSGBOX_DEFAULT
	closemessage
	fadescreenswapbuffers FADE_TO_BLACK
	playfanfare MUS_HEAL
	special HealPlayerParty
	waitfanfare
	fadescreenswapbuffers FADE_FROM_BLACK
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 5
	special EchoBond_Increment
	special EchoBond_Get
	buffernumberstring STR_VAR_1, VAR_RESULT
	msgbox BondOfEire_Campfire_Text_BondLevel, MSGBOX_DEFAULT
	release
	end

BondOfEire_Campfire_Text_WarmFire:
	.string "You bank the peat fire and sit\n"
	.string "quietly beside your partner.$"

BondOfEire_Campfire_Text_BondLevel:
	.string "The party is fully rested!\n"
	.string "Echo Bond rose to {STR_VAR_1}!$"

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
	lock
	faceplayer
	goto_if_eq VAR_RINNUA_TOWN_STATE, 1, BOND_RinnuaTown_EventScript_DummyGoHome
	msgbox BOND_RinnuaTown_Text_RoadblockedNoPartner, MSGBOX_DEFAULT
	release
	end

BOND_RinnuaTown_EventScript_DummyGoHome::
	msgbox BOND_RinnuaTown_Text_RoadblockedGoHome, MSGBOX_DEFAULT
	release
	end

BOND_RinnuaTown_EventScript_LabSign::
msgbox BOND_RinnuaTown_Text_LabSign, MSGBOX_SIGN
end

BOND_RinnuaTown_Text_LabSign:
	.string "O'Cadhain Field Station\n"
	.string "-- Shut since three winters ago --\p"
	.string "A weathered brass plaque reads:\n"
	.string "'A bond forged in trust\p"
	.string "needs no cage.'$"

BOND_RinnuaTown_EventScript_WeatherNPC::
	lock
	faceplayer
	goto_if_set FLAG_BOND_GOT_ROCKRUFF, BOND_RinnuaTown_EventScript_WeatherAfter
	msgbox BOND_RinnuaTown_Text_WeatherBefore, MSGBOX_DEFAULT
	release
	end

BOND_RinnuaTown_EventScript_WeatherAfter::
	msgbox BOND_RinnuaTown_Text_WeatherAfter, MSGBOX_DEFAULT
	release
	end

BOND_RinnuaTown_Text_Weather:
.string "That sea breeze never gets old.\nYou can taste the salt on your\plips long after you leave this town.$"

BOND_RinnuaTown_EventScript_BondHintNPC::
	lock
	faceplayer
	goto_if_set FLAG_BOND_GOT_ROCKRUFF, BOND_RinnuaTown_EventScript_BondHintAfter
	msgbox BOND_RinnuaTown_Text_BondHintBefore, MSGBOX_DEFAULT
	release
	end

BOND_RinnuaTown_EventScript_BondHintAfter::
	msgbox BOND_RinnuaTown_Text_BondHintAfter, MSGBOX_DEFAULT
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
        closemessage
        applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
        waitmovement 0
        releaseall
        end

BOND_RinnuaTown_EventScript_TriggerGoHome::
        msgbox BOND_RinnuaTown_Text_RoadblockedGoHome, MSGBOX_DEFAULT
        closemessage
        applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
        waitmovement 0
        releaseall
        end

BOND_RinnuaTown_Text_RoadblockedNoPartner:
	.string "Hold on there, Ciarán!\n"
	.string "The wild Pokémon up past the gate\p"
	.string "have been spooked all week.\n"
	.string "I can't let you up the north road\p"
	.string "without a partner Pokémon.\n"
	.string "Check down by the sea cliffs first.$"

BOND_RinnuaTown_Text_RoadblockedGoHome:
	.string "Well, look at you--a Rockruff!\n"
	.string "And it chose you on its own?\p"
	.string "Before you head north, go check in\n"
	.string "with your Mam. She's been holding\p"
	.string "onto something of your Da's\n"
	.string "for a long time now.$"

BOND_RinnuaTown_Text_WeatherBefore:
	.string "Nothing beats this Atlantic air.\n"
	.string "Though the fog off the cliffs has\p"
	.string "felt heavier since your Da left\n"
	.string "three winters back.$"

BOND_RinnuaTown_Text_WeatherAfter:
	.string "A Rockruff walking right at your\n"
	.string "heels! You've got your Da's way\p"
	.string "with Pokémon, Ciarán.\n"
	.string "He'd be proud to see that.$"

BOND_RinnuaTown_Text_BondHintBefore:
	.string "A Poké Ball isn't meant to be a\n"
	.string "trap, lad.\p"
	.string "When you spar fairly and earn a\n"
	.string "Pokémon's trust, it answers the\p"
	.string "ball by choice.$"

BOND_RinnuaTown_Text_BondHintAfter:
	.string "Wait--did you see those folks in\n"
	.string "dark coats asking round town?\p"
	.string "They wanted to know where Rowan's\n"
	.string "notes were kept, then headed north.\p"
	.string "Keep your wits about you out there.$"

.align 2
BOND_CiaransHouse_ParentsRoom_MapScripts::
	.byte 0

BOND_CiaransHouse_ParentsRoom_EventScript_Dresser::
	msgbox BOND_CiaransHouse_ParentsRoom_Text_Dresser, MSGBOX_SIGN
	end

BOND_CiaransHouse_ParentsRoom_Text_Dresser:
	.string "Rowan's spare field satchel sits\n"
	.string "neatly beside Mam's wool shawl.\p"
	.string "The room smells faintly of cedar\n"
	.string "and turf smoke.$"

BOND_CiaransHouse_2F_EventScript_DadPhoto::
	msgbox BOND_CiaransHouse_2F_Text_DadPhoto, MSGBOX_SIGN
	end

BOND_CiaransHouse_2F_Text_DadPhoto:
	.string "A framed photo sits on the desk.\p"
	.string "Your Da is grinning beside an\n"
	.string "ancient stone circle, a young\p"
	.string "Rockruff leaning against his boot.\p"
	.string "Scrawled on the back in faded ink:\n"
	.string "'North past Ballyduff. Wait for me.'$"

BOND_AnTineBheo_EventScript_Exit::
	lockall
	special Special_ReturnFromCamp
	waitstate
	releaseall
	end
