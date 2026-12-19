function spawn_entity(name) {
	++nspawn
	spawn[nspawn, "name"] = name
	spawn[nspawn, "x"] = xy[1]
	spawn[nspawn, "y"] = xy[2]
}

function place_block(name, variant) {
	++nblock
	block[nblock, "name"] = name
	block[nblock, "variant"] = variant
	block[nblock, "id"] = id
	block[nblock, "x"] = xy[1]
	block[nblock, "y"] = xy[2]

	bpos[xy[1],xy[2]] = nblock
}

{
	coord = $1
	gsub(/:$/, "", coord)
	split(coord, xy, ",")

	hex = $3
	color = substr(hex, 2, 6)

	rgba = $2
	gsub(/[()[[:space:]]]/, "", rgba)
	split(rgba, c, ",")

	id = 255 - (c[4]+0)
}

color == "FFBA02" { place_block("BLOCK_TYPE_ALTAR", 0) }
color == "4C4C4C" { place_block("BLOCK_TYPE_BARS", 0) }
color == "FFFF64" { place_block("BLOCK_TYPE_CHEST", 0) }
color == "C6C6C6" { place_block("BLOCK_TYPE_DOOR", 0) }
color == "00C2A7" { place_block("BLOCK_TYPE_FINAL_UNLOCK", 0) }
color == "FF0005" { place_block("BLOCK_TYPE_ICE", 0) }
color == "3F3F60" { place_block("BLOCK_TYPE_ICE", 1) }
color == "9E009E" { place_block("BLOCK_TYPE_LADDER", 0) }
color == "FF66FF" { place_block("BLOCK_TYPE_LADDER_UPPER", 0) }
color == "C6C697" { place_block("BLOCK_TYPE_LOCKED_DOOR", 0) }
color == "C1C14D" { place_block("BLOCK_TYPE_LOOT", 0) }
color == "009300" { place_block("BLOCK_TYPE_PIT", 0) }
color == "009380" { place_block("BLOCK_TYPE_PRESSURE_PLATE", 0) }
color == "749327" { place_block("BLOCK_TYPE_SPIRIT_WALL", 0) }
color == "00FFA7" { place_block("BLOCK_TYPE_SWITCH", 0) }
color == "FF3A02" { place_block("BLOCK_TYPE_TORCH", 0) }
color == "00FFFF" { place_block("BLOCK_TYPE_VANISH", 0) }
color == "1A2108" { place_block("BLOCK_TYPE_VOID", 0) }
color == "93FF9B" { place_block("BLOCK_TYPE_WALL", 0) }
color == "FFFFFF" { place_block("BLOCK_TYPE_WALL", 1) }
color == "0000FF" { place_block("BLOCK_TYPE_WATER", 0) }
color == "000056" { place_block("BLOCK_TYPE_WIN", 0) }
color == "653A00" { place_block("BLOCK_TYPE_WOODEN_PLANK", 0) }

color == "AA5500" { spawn_entity("boulder") }
color == "FF0000" { spawn_entity("bat") }
color == "FF0001" { spawn_entity("boss_bat") }
color == "FF0002" { spawn_entity("ogre") }
color == "FF0003" { spawn_entity("boss_ogre") }
color == "FF0004" { spawn_entity("eye") }
color == "FF0005" { spawn_entity("boss_eye") }
color == "FF0006" { spawn_entity("ghost") }
color == "FF0007" { spawn_entity("boss_ghost") }
color == "FFFF00" { spawn_entity("player") }
