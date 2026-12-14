with open("data/maps/BOND_Cliff/scripts.inc", "r") as f:
    content = f.read()

old = "        setflag FLAG_SYS_POKEDEX_GET\n        givemon SPECIES_ROCKRUFF, 5\n"
new = "        setflag FLAG_SYS_POKEDEX_GET\n        setflag FLAG_SYS_NATIONAL_DEX\n        givemon SPECIES_ROCKRUFF, 5\n"

assert content.count(old) == 1, f"Expected 1 match, found {content.count(old)}"
content = content.replace(old, new, 1)

with open("data/maps/BOND_Cliff/scripts.inc", "w") as f:
    f.write(content)
print("SUCCESS: National Dex flag set before givemon so Rockruff has a slot!")
