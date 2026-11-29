#include <nds.h>
#include <cstdlib>
#include <cstring>

static constexpr int SCREEN_W = 256;
static constexpr int SCREEN_H = 192;
static constexpr int FLOOR_Y = 164;
static constexpr int PLAYER_X = 42;
static constexpr int PLAYER_SIZE = 12;
static constexpr int LEVEL_END = 1100;

static u16* framebuffer;
static int playerY = FLOOR_Y - PLAYER_SIZE;
static int velocityY = 0;
static bool grounded = true;
static int worldX = 0;
static bool dead = false;
static bool won = false;

static constexpr int GRAVITY = 1;
static constexpr int JUMP_V = -10;
static constexpr int SPEED = 2;

struct Obstacle { int x, y, w, h; bool spike; };

// Test course: short spike patterns, blocks, and spaced combinations.
static Obstacle obstacles[] = {
    {150,FLOOR_Y-16,16,16,true},
    {220,FLOOR_Y-16,16,16,true},
    {280,FLOOR_Y-24,24,24,false},
    {360,FLOOR_Y-16,16,16,true},
    {420,FLOOR_Y-16,16,16,true},
    {500,FLOOR_Y-28,20,28,false},
    {590,FLOOR_Y-16,16,16,true},
    {650,FLOOR_Y-16,16,16,true},
    {730,FLOOR_Y-32,24,32,false},
    {820,FLOOR_Y-16,16,16,true},
    {900,FLOOR_Y-16,16,16,true},
    {970,FLOOR_Y-24,24,24,false}
};

static inline u16 rgb15(int r, int g, int b) { return RGB15(r, g, b); }

static void clearScreen(u16 color) {
    for (int i=0; i<SCREEN_W*SCREEN_H; ++i) framebuffer[i]=color;
}

static void drawRect(int x, int y, int w, int h, u16 color) {
    if (x<0) { w+=x; x=0; }
    if (y<0) { h+=y; y=0; }
    if (x+w>SCREEN_W) w=SCREEN_W-x;
    if (y+h>SCREEN_H) h=SCREEN_H-y;
    for (int yy=y; yy<y+h; ++yy)
        for (int xx=x; xx<x+w; ++xx)
            framebuffer[yy*SCREEN_W+xx]=color;
}

static void drawSpike(int x, int y, int w, int h, u16 color) {
    for (int row=0; row<h; ++row) {
        int half=(row*w)/h;
        int left=x+(w/2)-half, right=x+(w/2)+half;
        for (int col=left; col<=right; ++col)
            if (col>=0 && col<SCREEN_W && y+row>=0 && y+row<SCREEN_H)
                framebuffer[(y+row)*SCREEN_W+col]=color;
    }
}

static bool overlaps(int ax,int ay,int aw,int ah,int bx,int by,int bw,int bh) {
    return ax<bx+bw && ax+aw>bx && ay<by+bh && ay+ah>by;
}

static void resetGame() {
    playerY=FLOOR_Y-PLAYER_SIZE; velocityY=0; grounded=true;
    worldX=0; dead=false; won=false;
}

static void update() {
    scanKeys();
    int keys=keysDown();
    if (keys & KEY_START) resetGame();
    if (dead || won) return;

    if ((keys & (KEY_A|KEY_B|KEY_X|KEY_Y|KEY_L|KEY_R|KEY_UP)) && grounded) {
        velocityY=JUMP_V; grounded=false;
    }

    worldX += SPEED;
    velocityY += GRAVITY;
    playerY += velocityY;

    if (playerY+PLAYER_SIZE>=FLOOR_Y) {
        playerY=FLOOR_Y-PLAYER_SIZE; velocityY=0; grounded=true;
    }

    for (const auto& ob : obstacles) {
        int screenX=ob.x-worldX+PLAYER_X;
        if (screenX<-40 || screenX>SCREEN_W+40) continue;
        if (ob.spike) {
            if (overlaps(PLAYER_X,playerY,PLAYER_SIZE,PLAYER_SIZE,
                         screenX+3,ob.y+5,ob.w-6,ob.h-5)) dead=true;
        } else if (overlaps(PLAYER_X,playerY,PLAYER_SIZE,PLAYER_SIZE,
                            screenX,ob.y,ob.w,ob.h)) dead=true;
    }
    if (worldX>=LEVEL_END) won=true;
}

static void render() {
    clearScreen(rgb15(3,5,10));
    drawRect(0,FLOOR_Y,SCREEN_W,SCREEN_H-FLOOR_Y,rgb15(12,12,12));
    drawRect(0,FLOOR_Y-2,SCREEN_W,2,rgb15(20,20,20));

    for (const auto& ob : obstacles) {
        int sx=ob.x-worldX+PLAYER_X;
        if (sx<-40 || sx>SCREEN_W+40) continue;
        if (ob.spike) drawSpike(sx,ob.y,ob.w,ob.h,rgb15(31,0,0));
        else drawRect(sx,ob.y,ob.w,ob.h,rgb15(0,8,24));
    }

    // Finish marker
    int finishX=LEVEL_END-worldX+PLAYER_X;
    if (finishX>-10 && finishX<SCREEN_W)
        drawRect(finishX,FLOOR_Y-48,4,48,rgb15(0,31,20));

    drawRect(PLAYER_X,playerY,PLAYER_SIZE,PLAYER_SIZE,rgb15(0,31,0));
    if (dead) drawRect(100,70,56,8,rgb15(31,0,0));
    if (won) {
        drawRect(85,65,86,10,rgb15(0,31,0));
        drawRect(85,80,86,4,rgb15(31,31,31));
    }
    swiWaitForVBlank();
    bgUpdate();
}

int main() {
    videoSetMode(MODE_5_2D);
    vramSetBankA(VRAM_A_MAIN_BG);
    bgInit(BG2, BgType_Bmp16, BgSize_B16_256x256, 0, 0);
    framebuffer=(u16*)bgGetGfxPtr(BG2);
    consoleDemoInit();
    iprintf("Geometry Dash DS\n");
    iprintf("TEST LEVEL - NO MUSIC\n\n");
    iprintf("A/B/X/Y/L/R/UP: jump\nSTART: restart\n");
    iprintf("Reach the green finish!\n");

    resetGame();
    while (1) {
        update();
        render();
        swiWaitForVBlank();
    }
    return 0;
}
