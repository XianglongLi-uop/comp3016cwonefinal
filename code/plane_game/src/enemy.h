#pragma once

#include "sprite.h"
#include <easyx.h>


enum enemyType {
    enemyType0,//enemyplane1
    enemyType1,//enemyplane2
    enemyType2//enemyplane3
};

enum enemyStatus {//situation of enemy plane
    enemy_normal,
    enemy_down0,
    enemy_down1,
    enemy_down2,
    enemy_down3,
    enemy_down4,
    enemy_down5,
    enemy_destroy
};

struct enemy {
    struct sprite super;
    void (*hited)(struct enemy *);
    void (*destroy)(struct enemy*);

    IMAGE** imgArrEnemy;
    IMAGE** imgArrEnemyMask;
    enum enemyType enemyType;
    int v;
    int life;
    int enemyDownCnt;//destroy count
    int status;//record current situation
    int lastStatusBeforeDestroy;//situation before down
};

void enemyInit(struct enemy *);