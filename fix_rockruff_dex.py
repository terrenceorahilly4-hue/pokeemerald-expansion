with open("data/maps/BOND_Cliff/scripts.inc", "r") as f:
    content = f.read()

# We need to move FLAG_SYS_POKEDEX_GET to right before givemon
old_givemon = "        givemon SPECIES_ROCKRUFF, 5\n"
new_givemon = "        setflag FLAG_SYS_POKEDEX_GET\n        givemon SPECIES_ROCKRUFF, 5\n"

assert content.count(old_givemon) == 1, f"Expected 1 givemon, found {content.count(old_givemon)}"
content = content.replace(old_givemon, new_givemon, 1)

# Now remove the duplicate setflag in Mam's house (optional, but keeps it clean)
with open("data/maps/BOND_CiaransHouse_1F/scripts.inc", "r") as f:
    mam = f.read()

old_mam_flag = "        setflag FLAG_SYS_POKEDEX_GET\n        special SetUnlockedPokedexFlags\n"
new_mam_flag = "        special SetUnlockedPokedexFlags\n"
if old_mam_flag in mam:
    mam = mam.replace(old_mam_flag, new_mam_flag, 1)
    with open("data/maps/BOND_CiaransHouse_1F/scripts.inc", "w") as f:
        f.write(mam)

with open("data/maps/BOND_Cliff/scripts.inc", "w") as f:
    f.write(content)
print("SUCCESS: Moved FLAG_SYS_POKEDEX_GET before givemon so Rockruff registers in the Dex!")
