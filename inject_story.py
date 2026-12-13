import os
import re

def replace_text_block(filepath, label, new_text):
    if not os.path.exists(filepath):
        return
    with open(filepath, "r") as f:
        content = f.read()
    
    # Match from the label to the $ terminator
    pattern = re.compile(r"^" + re.escape(label) + r":\s*.*?\$", re.MULTILINE | re.DOTALL)
    if pattern.search(content):
        content = pattern.sub(new_text, content)
    else:
        if not content.endswith("\n"):
            content += "\n"
        content += "\n" + new_text + "\n"
    
    with open(filepath, "w") as f:
        f.write(content)

def replace_script_block(filepath, label, new_script):
    if not os.path.exists(filepath):
        return
    with open(filepath, "r") as f:
        content = f.read()
    
    pattern = re.compile(r"^" + re.escape(label) + r"::\s*.*?(?=\n\w+|\Z)", re.MULTILINE | re.DOTALL)
    if pattern.search(content):
        content = pattern.sub(new_script, content)
    else:
        if not content.endswith("\n"):
            content += "\n"
        content += "\n" + new_script + "\n"
    
    with open(filepath, "w") as f:
        f.write(content)

# --- 1. Cliff Texts ---
cliff_file = "data/maps/BOND_Cliff/scripts.inc"
replace_text_block(cliff_file, "BOND_Cliff_Text_EncounterThesis", """BOND_Cliff_Text_EncounterThesis:
	.string "The wild Rockruff watches you\\n"
	.string "from the edge of the sea cliff.\\p"
	.string "It doesn't bare its teeth or run.\\n"
	.string "It just studies you in the wind.\\p"
	.string "You don't reach for a Poké Ball.\\n"
	.string "You crouch and hold out a hand.\\p"
	.string "After a quiet heartbeat, Rockruff\\n"
	.string "steps up and nudges your palm.$"
""")
replace_text_block(cliff_file, "BOND_Cliff_Text_ObtainedRockruff", """BOND_Cliff_Text_ObtainedRockruff:
	.string "No battle. No cage. Pure trust.\\n"
	.string "Rockruff chose to walk beside you!$"
""")
replace_text_block(cliff_file, "BOND_Cliff_Text_GoHome", """BOND_Cliff_Text_GoHome:
	.string "Rockruff shakes the sea spray off\\n"
	.string "its coat and looks back toward town.\\p"
	.string "Better head home and show Mam\\n"
	.string "before taking the north road.$"
""")
replace_text_block(cliff_file, "BOND_Cliff_Text_StoneCairn", """BOND_Cliff_Text_StoneCairn:
	.string "A low stack of sea-smoothed stones\\n"
	.string "looks out over the Atlantic.\\p"
	.string "Someone tucked a sprig of dried\\n"
	.string "heather between the rocks years ago.\\p"
	.string "The wind smells of salt and rain.$"
""")

# --- 2. Mam's House Texts ---
mam_file = "data/maps/BOND_CiaransHouse_1F/scripts.inc"
replace_text_block(mam_file, "BOND_CiaransHouse_1F_Text_MumNormal", """BOND_CiaransHouse_1F_Text_MumNormal:
	.string "Mam: Morning, Ciarán.\\n"
	.string "Mind the wind if you go by the cliff.\\p"
	.string "They won't let anyone up the north\\n"
	.string "trail without a partner Pokémon.$"
""")
replace_text_block(mam_file, "BOND_CiaransHouse_1F_Text_MumSeesRockruff", """BOND_CiaransHouse_1F_Text_MumSeesRockruff:
	.string "Mam: ...Ciarán.\\n"
	.string "Look who's standing beside you.\\p"
	.string "Not a Poké Ball in sight--it just\\n"
	.string "walked off the cliffs with you?\\p"
	.string "Your Da spent years saying a real\\n"
	.string "bond starts with choice, not force.\\p"
	.string "Wait here a second, love.$"
""")
replace_text_block(mam_file, "BOND_CiaransHouse_1F_Text_MumGivesGear", """BOND_CiaransHouse_1F_Text_MumGivesGear:
	.string "Mam: I kept this locked away since\\n"
	.string "that parcel came eight months ago.\\p"
	.string "No return address. Just your Da's\\n"
	.string "pack, his Pokédex, and this note:\\p"
	.string "'They've found Sliabhán's trail.\\n"
	.string "They're using dark Poké Balls to\\p"
	.string "shatter the bond and force\\n"
	.string "Pokémon to obey.\\p"
	.string "I went looking for the old stag--\\n"
	.string "I won't let them cage it.'\\p"
	.string "If you're going after him, take\\n"
	.string "his old Camping Gear too.\\p"
	.string "Make a fire when the mist drops,\\n"
	.string "and look after your partner.$"
""")
replace_text_block(mam_file, "BOND_CiaransHouse_1F_Text_ReceivedPokedex", """BOND_CiaransHouse_1F_Text_ReceivedPokedex:
	.string "{PLAYER} received Dad's Pokédex!$"
""")
replace_text_block(mam_file, "BOND_CiaransHouse_1F_Text_MumGoodbye", """BOND_CiaransHouse_1F_Text_MumGoodbye:
	.string "Mam: The guard from the north gate\\n"
	.string "stopped by a minute ago.\\p"
	.string "He said strangers in dark coats\\n"
	.string "were asking about your Da's notes\\p"
	.string "just past Ballyduff Bog.\\n"
	.string "The road north is open now.\\p"
	.string "Don't go picking fights alone...\\n"
	.string "and Ciarán? Bring your Da home.$"
""")
replace_text_block(mam_file, "BOND_CiaransHouse_1F_Text_MumAfter", """BOND_CiaransHouse_1F_Text_MumAfter:
	.string "Mam: The kettle's always on if you\\n"
	.string "need a rest. Mind the bog mist!$"
""")

# --- 3. Town NPCs & Signs (custom_map_scripts.inc) ---
town_file = "data/scripts/custom_map_scripts.inc"
replace_text_block(town_file, "BOND_RinnuaTown_Text_RoadblockedNoPartner", """BOND_RinnuaTown_Text_RoadblockedNoPartner:
	.string "Hold on there, Ciarán!\\n"
	.string "The wild Pokémon up past the gate\\p"
	.string "have been spooked all week.\\n"
	.string "I can't let you up the north road\\p"
	.string "without a partner Pokémon.\\n"
	.string "Check down by the sea cliffs first.$"
""")
replace_text_block(town_file, "BOND_RinnuaTown_Text_RoadblockedGoHome", """BOND_RinnuaTown_Text_RoadblockedGoHome:
	.string "Well, look at you--a Rockruff!\\n"
	.string "And it chose you on its own?\\p"
	.string "Before you head north, go check in\\n"
	.string "with your Mam. She's been holding\\p"
	.string "onto something of your Da's\\n"
	.string "for a long time now.$"
""")
replace_text_block(town_file, "BOND_RinnuaTown_Text_LabSign", """BOND_RinnuaTown_Text_LabSign:
	.string "O'Cadhain Field Station\\n"
	.string "-- Shut since three winters ago --\\p"
	.string "A weathered brass plaque reads:\\n"
	.string "'A bond forged in trust\\p"
	.string "needs no cage.'$"
""")
replace_text_block(town_file, "BOND_RinnuaTown_Text_WeatherBefore", """BOND_RinnuaTown_Text_WeatherBefore:
	.string "Nothing beats this Atlantic air.\\n"
	.string "Though the fog off the cliffs has\\p"
	.string "felt heavier since your Da left\\n"
	.string "three winters back.$"
""")
replace_text_block(town_file, "BOND_RinnuaTown_Text_WeatherAfter", """BOND_RinnuaTown_Text_WeatherAfter:
	.string "A Rockruff walking right at your\\n"
	.string "heels! You've got your Da's way\\p"
	.string "with Pokémon, Ciarán.\\n"
	.string "He'd be proud to see that.$"
""")
replace_text_block(town_file, "BOND_RinnuaTown_Text_BondHintBefore", """BOND_RinnuaTown_Text_BondHintBefore:
	.string "A Poké Ball isn't meant to be a\\n"
	.string "trap, lad.\\p"
	.string "When you spar fairly and earn a\\n"
	.string "Pokémon's trust, it answers the\\p"
	.string "ball by choice.$"
""")
replace_text_block(town_file, "BOND_RinnuaTown_Text_BondHintAfter", """BOND_RinnuaTown_Text_BondHintAfter:
	.string "Wait--did you see those folks in\\n"
	.string "dark coats asking round town?\\p"
	.string "They wanted to know where Rowan's\\n"
	.string "notes were kept, then headed north.\\p"
	.string "Keep your wits about you out there.$"
""")

# --- 4. Reactive NPC Scripts ---
replace_script_block(town_file, "BOND_RinnuaTown_EventScript_WeatherNPC", """BOND_RinnuaTown_EventScript_WeatherNPC::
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
""")
replace_script_block(town_file, "BOND_RinnuaTown_EventScript_BondHintNPC", """BOND_RinnuaTown_EventScript_BondHintNPC::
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
""")
replace_script_block(town_file, "BOND_RinnuaTown_EventScript_LabSign", """BOND_RinnuaTown_EventScript_LabSign::
	msgbox BOND_RinnuaTown_Text_LabSign, MSGBOX_SIGN
	end
""")

# --- 5. Neighbour Texts ---
neigh_file = "data/maps/BOND_NeighboursHouse_1F/scripts.inc"
replace_text_block(neigh_file, "BOND_NeighboursHouse_1F_Text_NeighbourBefore", """BOND_NeighboursHouse_1F_Text_NeighbourBefore:
	.string "Aoife: Your Mam told me you were\\n"
	.string "heading down to the cliffs today.\\p"
	.string "Be gentle out there. Wild Pokémon\\n"
	.string "remember kindness longer than fear.$"
""")
replace_text_block(neigh_file, "BOND_NeighboursHouse_1F_Text_NeighbourAfter", """BOND_NeighboursHouse_1F_Text_NeighbourAfter:
	.string "Aoife: Oh, look at the pair of you!\\n"
	.string "It's good seeing someone in Rinnua\\p"
	.string "with a partner by their side again.\\n"
	.string "Stay safe on the bog road, Ciarán.$"
""")

# --- 6. 2F Bedroom Photo ---
replace_text_block("data/maps/BOND_CiaransHouse_2F/scripts.inc", "BOND_CiaransHouse_2F_Text_DadPhoto", """BOND_CiaransHouse_2F_Text_DadPhoto:
	.string "A framed photo sits on the desk.\\p"
	.string "Your Da is grinning beside an\\n"
	.string "ancient stone circle, a young\\p"
	.string "Rockruff leaning against his boot.\\p"
	.string "Scrawled on the back in faded ink:\\n"
	.string "'North past Ballyduff. Wait for me.'$"
""")

print("SUCCESS: All story dialogue and NPC logic injected!")
