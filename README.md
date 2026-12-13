# Orb Arena

Top-down arena shooter built with **Unreal Engine 5.6** (Blueprints + C++).
The player moves around a closed arena, is chased by AI enemies and picks up healing orbs to survive.

![Arena overview](Docs/screenshots/02_Vue_Arene.jpg)

## Features

- **Top-down player**: Spring Arm camera at -60°, movement with Enhanced Input (`IMC_TopDown`, WASD/ZQSD + gamepad stick).
- **Shared health system**: `BP_Character` parent class (health, max health, death), damage through the `BPI_Damageable` Blueprint interface, health clamped between 0 and max.
- **Enemy AI**: `AIC_Enemy` controller chasing the player with `AI MoveTo` on a NavMesh; contact damage driven by a looping timer.
- **Health orbs**: rotating pickups that restore +25 HP.
- **Dynamic materials**: player and enemy colours set in the Construction Script with dynamic material instances.
- **C++ gameplay module** (`Source/OrbArena`): game mode with waves, score and lives, enemy spawner, gun and projectiles, HUD and Game Over widgets (UMG).
- Lighting: Directional Light, Sky Atmosphere, Volumetric Clouds, Exponential Height Fog, Post Process exposure.

## Screenshots

| In game: enemies reach the player | Health orb picked up |
|---|---|
| ![Combat](Docs/screenshots/16_EnJeu_Contact_Ennemi_PV.jpg) | ![Orb](Docs/screenshots/17_EnJeu_Orbe_Ramasse_Ennemis_Morts.jpg) |

| NavMesh | Enemy AI (Blueprint) |
|---|---|
| ![NavMesh](Docs/screenshots/13_Niveau_NavMesh.jpg) | ![AI](Docs/screenshots/12_AIC_Enemy_EventGraph.jpg) |

## Project structure

```
Content/
  Maps/MainMap.umap
  OrbArena/
    Core/      AI, Characters, Interface, Materials, Pickups, Projectile, UI, Weapons, BP_GameMode
    Inputs/    IA_Move, IA_FireProjectile, IA_AutoFire, IA_MouseMove, IMC_TopDown
Source/OrbArena/   C++ classes (OrbGameMode, OrbCharacter, OrbPlayer, OrbEnemy, OrbEnemySpawner, OrbGun, OrbProjectile, OrbHealthOrb, widgets)
```

## Opening the project

1. Install **Unreal Engine 5.6** and Visual Studio 2022 (C++ game development workload).
2. Right-click `OrbArena.uproject` → *Generate Visual Studio project files*, then open it.

> Third-party assets (Manny character, Starter Content, Fab props, audio) are **not included** in this repository.
> Add the Starter Content and migrate the Manny character from the Third Person template to restore the missing meshes.

## Context

Practical exam, Unreal Engine course - 5th year, VR & Game Engineering, EPI Digital School (Sousse, Tunisia), December 2026.

**Author:** Rawane Ben Ismail - [LinkedIn](https://www.linkedin.com/in/rawane-ben-ismail/)
