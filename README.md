# Arqana

A first-person roguelike shooter made in **Unreal Engine 5** with C++. It was my solo final project in the 3rd year of university.

Each level is a randomly generated hexagon map full of enemies. Clear the level, pick an upgrade and keep going for as long as you can.

## Features

- **Playable classes**, each with its own stats, weapon and special ability:

  | Class | Weapon | Special ability |
  |-------|--------|-----------------|
  | **The Fool** | Spellbook | – (starter class) |
  | **Strength** | Spellbook | Doubles damage but halves movement speed for 5 s |
  | **The Emperor** | Staff | Damages every enemy in a radius around the player |
  | **The World** | Spellbook | Slows down time for everything except the player |

  Strength and The Emperor are unlocked through progress, which is stored in a save file. The save file also keeps the high score.
- **Procedural hex terrain:** hexagon tiles with Perlin-noise heights. Each map also gets a random number of traps and towers.
- **Enemies:** melee enemies and ranged enemies that shoot from the towers, plus a **boss every 3rd level**. The number of enemies goes up with each level.
- **Roguelike progression:**
  - after clearing a level you choose an upgrade (health, dexterity, strength, crit damage, crit chance or ability cooldown)
  - each level can start with a random buff or debuff
  - after a level, either a shop NPC or a regular NPC can show up

## Source structure

```
Source/Arqana/
├── Enemy/        # BaseEnemy, MeleeEnemy, RangedEnemy, BossEnemy
├── GameMode/     # GameManager (level flow, spawning, upgrades), GameInstance, SaveGame, GameMode
├── HUD/          # HUD and character selection widget
├── Player/       # Base PlayerCharacter and the class characters
├── Projectile/   # Player and enemy projectiles
├── Weapon/       # BaseWeapon, Spellbook, Staff
├── World/        # WorldGenerator (hex grid + Perlin noise)
└── Arqana.cpp/.h
```

## Note

This repository contains **only the C++ source files**. The `Content` folder (Blueprints, meshes, widgets, maps) is not included, so the project won't build or run as it is.
