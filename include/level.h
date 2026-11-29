#ifndef GDD_LEVEL_H
#define GDD_LEVEL_H

#include <nds.h>

struct LevelObject {
    int x;
    int y;
    int width;
    int height;
    bool spike;
};

extern const LevelObject TEST_LEVEL[];
extern const unsigned int TEST_LEVEL_OBJECT_COUNT;
extern const int TEST_LEVEL_LENGTH;

#endif
