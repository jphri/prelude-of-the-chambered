#!/usr/bin/env python3

import sys
from PIL import Image

width = 0
height = 0

blocks   = []
entities = []

def process_block(block, bid, x, y, pitch):
    blocks.append(f"[{x + y * pitch}] = {{ .type = {block}, .id = {bid} }}")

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

                block = None
                if col == 0x93FF9B: block = "BLOCK_TYPE_WALL"
                if col == 0x009300: block = "BLOCK_TYPE_PIT"
                if col == 0xFFFFFF: block = "BLOCK_TYPE_WALL"
                if col == 0x00FFFF: block = "BLOCK_TYPE_VANISH"
                if col == 0xFFFF64: block = "BLOCK_TYPE_CHEST"
                if col == 0x0000FF: block = "BLOCK_TYPE_WATER"
                if col == 0xFF3A02: block = "BLOCK_TYPE_TORCH"
                if col == 0x4C4C4C: block = "BLOCK_TYPE_BARS"
                if col == 0xFF66FF: block = "BLOCK_TYPE_LADDER_UPPER"
                if col == 0x9E009E: block = "BLOCK_TYPE_LADDER"
                if col == 0xC1C14D: block = "BLOCK_TYPE_LOOT"
                if col == 0xC6C6C6: block = "BLOCK_TYPE_DOOR"
                if col == 0x00FFA7: block = "BLOCK_TYPE_SWTICH"
                if col == 0x009380: block = "BLOCK_TYPE_PRESSURE_PLATE"
                if col == 0xff0005: block = "BLOCK_TYPE_ICE"
                if col == 0x3F3F60: block = "BLOCK_TYPE_ICE"
                if col == 0xC6C697: block = "BLOCK_TYPE_LOCKED_DOOR"
                if col == 0xFFBA02: block = "BLOCK_TYPE_ALTAR"
                if col == 0x749327: block = "BLOCK_TYPE_SPIRIT_WALL"
                if col == 0x1A2108: block = "BLOCK_TYPE_BLOCK"
                if col == 0x00C2A7: block = "BLOCK_TYPE_FINAL_UNLOCK"
                if col == 0x000056: block = "BLOCK_TYPE_WIN"
                if col == 0xFFFF00: block = "BLOCK_TYPE_SPAWN"
                if col == 0x653A00: block = "BLOCK_TYPE_WOODEN_PLANK"
                if col == 0xAA5500: block = "BLOCK_TYPE_SPAWN_BOULDER"
                if col == 0xFF0000: block = "BLOCK_TYPE_SPAWN_BAT"
                if col == 0xFF0001: block = "BLOCK_TYPE_SPAWN_BAT_BOSS"
                if col == 0xFF0002: block = "BLOCK_TYPE_SPAWN_OGRE"
                if col == 0xFF0003: block = "BLOCK_TYPE_SPAWN_OGRE_BOSS"
                if col == 0xff0004: block = "BLOCK_TYPE_SPAWN_EYE"
                if col == 0xff0005: block = "BLOCK_TYPE_SPAWN_EYE_BOSS"
                if col == 0xff0006: block = "BLOCK_TYPE_SPAWN_GHOST"
                if col == 0xff0007: block = "BLOCK_TYPE_SPAWN_GHOST_BOSS"
                if col == 0x1A2108: block = "BLOCK_TYPE_VOID"
                if col == 0x00FFA7: block = "BLOCK_TYPE_SWITCH"

                if block:
                    process_block(block, 0xFF - a, x, y, width)
                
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
