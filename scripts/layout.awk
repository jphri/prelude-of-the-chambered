function pre_process_torch(nblock, x, y) {
	if(block[bpos[x-1, y], "name"] == "BLOCK_TYPE_WALL") {
		block[nblock, "offset_x"] =  0.4 * 127;
		return
	}

	if(block[bpos[x+1, y], "name"] == "BLOCK_TYPE_WALL") {
		block[nblock, "offset_x"] = -0.4 * 127;
		return
	}

	if(block[bpos[x, y-1], "name"] == "BLOCK_TYPE_WALL") {
		block[nblock, "offset_y"] = -0.4 * 127;
		return
	}

	if(block[bpos[x, y+1], "name"] == "BLOCK_TYPE_WALL") {
		block[nblock, "offset_y"] =  0.4 * 127;
		return
	}
}

function pre_process_door(nblock, x, y) {
	block[nblock, "vertical"] = block[bpos[x, y-1], "name"] == "BLOCK_TYPE_WALL" && block[bpos[x, y+1], "name"] == "BLOCK_TYPE_WALL" 
}

END {
	printf "Block %s_level_layout[MAP_WIDTH * MAP_HEIGHT] = {\n", name
	for(i = 1; i <= nblock; i++) {
		if(block[i, "name"] == "BLOCK_TYPE_TORCH")
			pre_process_torch(i, block[i, "x"], block[i, "y"])

		if(block[i, "name"] == "BLOCK_TYPE_DOOR")
			pre_process_door(i, block[i, "x"], block[i, "y"])

		if(block[i, "name"] == "BLOCK_TYPE_LOCKED_DOOR")
			pre_process_door(i, block[i, "x"], block[i, "y"])

		printf("[%d + %d * MAP_WIDTH] = { .type = %s, .variant = %d, .id = %d, .offset = { %d, %d }, .vertical = %d },\n", 
			63 - block[i, "x"], block[i, "y"], 
			block[i, "name"], block[i, "variant"], block[i, "id"],
			block[i, "offset_x"], block[i, "offset_y"],
			block[i, "vertical"])
	}
	printf "};\n\n"

	printf "void %s_level_init() {\n", name
	for(i = 1; i <= nspawn; i++) {
		printf "\tlevel_spawn_entity(\"%s\", \"%s\", %d, %d);\n", spawn[i, "name"], name, 63 - spawn[i, "x"], spawn[i, "y"]
	}
	printf "}\n"
}
