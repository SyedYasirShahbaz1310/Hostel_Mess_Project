#ifndef FILES_H
#define FILES_H

#include "data.h"

void makeBackup(string filename);
void writeAudit(string message);

Config loadConfig();
void saveConfig(Config cfg);

int loadStudents(Student list[]);
void saveStudents(Student list[], int count);

int loadMenus(DailyMenu logs[]);
void saveMenus(DailyMenu logs[], int count);

#endif