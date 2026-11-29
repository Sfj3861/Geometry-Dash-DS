#include "player.h"

namespace {
constexpr int PLAYER_SIZE = 12;
constexpr int GRAVITY = 1;
constexpr int JUMP_VELOCITY = -10;
}

void playerReset(Player& player) {
    player.y = 152;
    player.previousY = player.y;
    player.velocityY = 0;
    player.grounded = true;
    player.dead = false;
}

void playerUpdate(Player& player, bool jumpPressed, int floorY) {
    if (player.dead) return;

    player.previousY = player.y;

    if (jumpPressed && player.grounded) {
        player.velocityY = JUMP_VELOCITY;
        player.grounded = false;
    }

    player.velocityY += GRAVITY;
    if (player.velocityY > 8) player.velocityY = 8;
    player.y += player.velocityY;

    if (player.y + PLAYER_SIZE >= floorY) {
        player.y = floorY - PLAYER_SIZE;
        player.velocityY = 0;
        player.grounded = true;
    }
}
