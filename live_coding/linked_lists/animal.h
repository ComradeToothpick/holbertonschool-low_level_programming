#ifndef ANIMAL_H
#define ANIMAL_H

#include "genericlist.h"

typedef struct animal_s{
	char *name;
	unsigned int age;
	char *location;
} animal_t;

void print_animal(void *data);
animal_t *create_animal(char *name, unsigned int age, char *location);

#endif
