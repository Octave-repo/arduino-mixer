#ifndef CONFIG_H
#define CONFIG_H

#include "headers.h"

char **load_config(FILE *file);
int save_config(FILE * file, char *folder1, char *folder2);

#endif