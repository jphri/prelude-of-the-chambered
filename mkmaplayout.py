#!/usr/bin/env python3

import sys
from PIL import Image

width = 0
height = 0

blocks   = []
entities = []
block_map = { }

def add_to_list(name, *colors):
    for variant, color in enumerate(colors):
        block_map[color] = { 'name': name, 'variant': variant }

add_to_list('BLOCK_TYPE_ALTAR', 0xFFBA02)
add_to_list('BLOCK_TYPE_BARS', 0x4C4C4C)
add_to_list('BLOCK_TYPE_CHEST', 0xFFFF64)
add_to_list('BLOCK_TYPE_DOOR', 0xC6C6C6)
add_to_list('BLOCK_TYPE_FINAL_UNLOCK', 0x00C2A7)
add_to_list('BLOCK_TYPE_ICE, 0x3F3F60', 0xff0005)
add_to_list('BLOCK_TYPE_LADDER', 0x9E009E)
add_to_list('BLOCK_TYPE_LADDER_UPPER', 0xFF66FF)
add_to_list('BLOCK_TYPE_LOCKED_DOOR', 0xC6C697)
add_to_list('BLOCK_TYPE_LOOT', 0xC1C14D)
add_to_list('BLOCK_TYPE_PIT', 0x009300)
add_to_list('BLOCK_TYPE_PRESSURE_PLATE', 0x009380)
add_to_list('BLOCK_TYPE_SPAWN', 0xFFFF00)
add_to_list('BLOCK_TYPE_SPAWN_BAT', 0xFF0000)
add_to_list('BLOCK_TYPE_SPAWN_BAT_BOSS', 0xFF0001)
add_to_list('BLOCK_TYPE_SPAWN_BOULDER', 0xAA5500)
add_to_list('BLOCK_TYPE_SPAWN_EYE', 0xff0004)
add_to_list('BLOCK_TYPE_SPAWN_EYE_BOSS', 0xff0005)
add_to_list('BLOCK_TYPE_SPAWN_GHOST', 0xff0006)
add_to_list('BLOCK_TYPE_SPAWN_GHOST_BOSS', 0xff0007)
add_to_list('BLOCK_TYPE_SPAWN_OGRE', 0xFF0002)
add_to_list('BLOCK_TYPE_SPAWN_OGRE_BOSS', 0xFF0003)
add_to_list('BLOCK_TYPE_SPIRIT_WALL', 0x749327)
add_to_list('BLOCK_TYPE_SWITCH', 0x00FFA7)
add_to_list('BLOCK_TYPE_TORCH', 0xFF3A02)
add_to_list('BLOCK_TYPE_VANISH', 0x00FFFF)
add_to_list('BLOCK_TYPE_VOID', 0x1A2108)
add_to_list('BLOCK_TYPE_WALL', 0x93FF9B, 0xFFFFFF)
add_to_list('BLOCK_TYPE_WATER', 0x0000FF)
add_to_list('BLOCK_TYPE_WIN', 0x000056)
add_to_list('BLOCK_TYPE_WOODEN_PLANK', 0x653A00)

def process_block(block, bid, x, y, pitch):
    blocks.append(f"[{x + y * pitch}] = {{ .type = {block['name']}, .variant = {block['variant']}, .id = {bid} }}")

def ler_pixels_em_hex(caminho_imagem):
    try:
        global width, height
        img = Image.open(caminho_imagem)
        img = img.convert("RGBA")
        
        width, height = img.size
        pixels = img.load()

        for y in range(width):
            for x in range(height):
                r, g, b, a = pixels[x, y]
                col = r << 16 | g << 8 | b

                if col in block_map:
                    process_block(block_map[col], 0xFF - a, x, y, width)
                
    except FileNotFoundError:
        print(f"Erro: O arquivo '{caminho_imagem}' não foi encontrado.")
    except Exception as e:
        print(f"Ocorreu um erro: {e}")

if __name__ == "__main__":
    ler_pixels_em_hex(sys.argv[1],)
    block_string = ',\n'.join(blocks)
    print(f"""
Block {sys.argv[2]}_layout[MAP_WIDTH * MAP_HEIGHT] = {{
    {block_string}
}};
    """)
