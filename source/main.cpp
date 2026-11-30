#include <nds.h>
#include "player.h"
#include "level.h"

namespace {
constexpr int SCREEN_W = 256, SCREEN_H = 192, FLOOR_Y = 164;
constexpr int PLAYER_X = 42, PLAYER_SIZE = 12, SCROLL_SPEED = 2;
u16* framebuffer = 0;
Player player;
int worldX = 0;
bool levelWon = false;

inline u16 color(int r,int g,int b) { return RGB15(r,g,b); }
void clearScreen(u16 c) { for (int i=0;i<SCREEN_W*SCREEN_H;++i) framebuffer[i]=c; }
void rect(int x,int y,int w,int h,u16 c) {
    if(x<0){w+=x;x=0;} if(y<0){h+=y;y=0;}
    if(x+w>SCREEN_W)w=SCREEN_W-x; if(y+h>SCREEN_H)h=SCREEN_H-y;
    if(w<=0||h<=0)return;
    for(int yy=y;yy<y+h;++yy) for(int xx=x;xx<x+w;++xx) framebuffer[yy*SCREEN_W+xx]=c;
}
void spike(int x,int y,int w,int h,u16 c) {
    for(int row=0;row<h;++row) {
        int half=(row*w)/(2*h), left=x+w/2-half, right=x+w/2+half;
        for(int col=left;col<=right;++col)
            if(col>=0&&col<SCREEN_W&&y+row>=0&&y+row<SCREEN_H)
                framebuffer[(y+row)*SCREEN_W+col]=c;
    }
}
bool overlap(int ax,int ay,int aw,int ah,int bx,int by,int bw,int bh) {
    return ax<bx+bw&&ax+aw>bx&&ay<by+bh&&ay+ah>by;
}
void resetGame(){playerReset(player);worldX=0;levelWon=false;}
void updateGame() {
    scanKeys(); int pressed=keysDown();
    if(pressed&KEY_START){resetGame();return;}
    if(player.dead||levelWon)return;
    bool jump=(pressed&(KEY_A|KEY_B|KEY_X|KEY_Y|KEY_L|KEY_R|KEY_UP))!=0;
    playerUpdate(player,jump,FLOOR_Y); worldX+=SCROLL_SPEED;
    for(unsigned int i=0;i<TEST_LEVEL_OBJECT_COUNT;++i) {
        const LevelObject& ob=TEST_LEVEL[i]; int sx=ob.x-worldX+PLAYER_X;
        if(sx < -32 || sx > SCREEN_W+32)continue;
        if(ob.spike) {
            if(overlap(PLAYER_X+2,player.y+3,PLAYER_SIZE-4,PLAYER_SIZE-3,
                       sx+3,ob.y+5,ob.width-6,ob.height-5)) player.dead=true;
        } else {
            int oldBottom=player.previousY+PLAYER_SIZE, newBottom=player.y+PLAYER_SIZE;
            bool horizontal=PLAYER_X<sx+ob.width&&PLAYER_X+PLAYER_SIZE>sx;
            if(horizontal&&player.velocityY>=0&&oldBottom<=ob.y&&newBottom>=ob.y) {
                player.y=ob.y-PLAYER_SIZE; player.velocityY=0; player.grounded=true;
            } else if(overlap(PLAYER_X,player.y,PLAYER_SIZE,PLAYER_SIZE,sx,ob.y,ob.width,ob.height)) {
                player.dead=true;
            }
        }
    }
    if(worldX>=TEST_LEVEL_LENGTH)levelWon=true;
}
void renderGame() {
    clearScreen(color(3,5,10));
    rect(0,FLOOR_Y,SCREEN_W,SCREEN_H-FLOOR_Y,color(12,12,12));
    rect(0,FLOOR_Y-2,SCREEN_W,2,color(20,20,20));
    for(unsigned int i=0;i<TEST_LEVEL_OBJECT_COUNT;++i) {
        const LevelObject& ob=TEST_LEVEL[i]; int sx=ob.x-worldX+PLAYER_X;
        if(sx < -32 || sx > SCREEN_W+32)continue;
        if(ob.spike)spike(sx,ob.y,ob.width,ob.height,color(31,0,0));
        else rect(sx,ob.y,ob.width,ob.height,color(0,8,24));
    }
    int finishX=TEST_LEVEL_LENGTH-worldX+PLAYER_X;
    if(finishX>=0&&finishX<SCREEN_W)rect(finishX,FLOOR_Y-48,4,48,color(0,31,20));
    rect(PLAYER_X,player.y,PLAYER_SIZE,PLAYER_SIZE,color(0,31,0));
    if(player.dead)rect(86,70,84,10,color(31,0,0));
    if(levelWon)rect(86,70,84,10,color(0,31,0));
    swiWaitForVBlank();
}
}
int main() {
    videoSetMode(MODE_5_2D); vramSetBankA(VRAM_A_MAIN_BG);
    int bg = bgInit(2, BgType_Bmp16, BgSize_B16_256x256, 0, 0);
    bgSetPriority(bg, 0);
    bgShow(bg);
    framebuffer = static_cast<u16*>(bgGetGfxPtr(bg));
    resetGame();
    while(true){updateGame();renderGame();}
    return 0;
}
