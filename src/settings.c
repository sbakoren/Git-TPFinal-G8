#include "settings.h"

Settings settings = {
    .symbolAlive = 'X',
    .symbolDead = '.',
    .density = 30,
    .toroidal = 0
};

void initSettings(void)
{
    settings.symbolAlive = 'X';
    settings.symbolDead = '.';
    settings.density = 30;
    settings.toroidal = 0;
}
