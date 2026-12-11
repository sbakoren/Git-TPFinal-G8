#ifndef SETTINGS_H
#define SETTINGS_H

typedef struct {
    char symbolAlive;
    char symbolDead;
    int density;
    int toroidal;
} Settings;

extern Settings settings;
void initSettings(void);

#endif
