#ifndef GDD_PLAYER_H
#define GDD_PLAYER_H

#include <nds.h>

struct Player {
    int y;
    int previousY;
    int velocityY;
    bool grounded;
    bool dead;
};

void playerReset(Player& player);
void playerUpdate(Player& player, bool jumpPressed, int floorY);

#endif
