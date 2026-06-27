#include "CollisionSystem.hpp"

// ── CollisionSystem::resolve ──────────────────────────────────
// Three independent sections:
//   1. Player vs Obstacles  (levels 1–4)
//   2. Player vs Keys       (levels 1–4)
//   3. Player vs Boss projectiles (level 5)
// Returns the number of lives lost so the caller can trigger sounds.

void CollisionSystem::resolve(World& world) {

    // ── 1. Player vs Obstacles (levels 1–4) ──────────────────
    if (world.currentLevel < 5) {
        for (auto& obstacle : world.obstacles) {
            if (!obstacle.isActive()) continue;

            if (world.player.getBounds().findIntersection(obstacle.getBounds())) {
                world.player.onHit();
                obstacle.deactivate();
            }
        }
    }

    // ── 2. Player vs Keys (levels 1–4) ───────────────────────
    if (world.currentLevel < 5) {
        for (auto& key : world.keys) {
            if (!key.isActive()) continue;

            if (world.player.getBounds().findIntersection(key.getBounds())) {
                key.deactivate();
                world.keysCollected++;
            }
        }
    }

    // ── 3. Player vs Boss projectiles (level 5) ───────────────
    // Disabled during the phase transition so the player cannot
    // be damaged while the cutscene overlay is showing.
    if (world.currentLevel == 5 && !world.boss.isTransitioning()) {
        for (auto& proj : world.boss.getProjectiles()) {
            if (!proj.active) continue;

            if (world.player.getBounds().findIntersection(proj.getBounds())) {
                world.player.onHit();
                proj.active = false;
            }
        }
    }
}
