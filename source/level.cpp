#include "level.h"

const LevelObject TEST_LEVEL[] = {
    {150,148,16,16,true},
    {220,148,16,16,true},
    {280,140,24,24,false},
    {360,148,16,16,true},
    {420,148,16,16,true},
    {500,136,20,28,false},
    {590,148,16,16,true},
    {650,148,16,16,true},
    {730,132,24,32,false},
    {820,148,16,16,true},
    {900,148,16,16,true},
    {970,140,24,24,false}
};

const unsigned int TEST_LEVEL_OBJECT_COUNT =
    sizeof(TEST_LEVEL) / sizeof(TEST_LEVEL[0]);
const int TEST_LEVEL_LENGTH = 1100;
