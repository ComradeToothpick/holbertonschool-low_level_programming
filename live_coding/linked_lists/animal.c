#include "animal.h"

void print_animal(void *data){
	animal_t *animal = data;
	printf("name: %s\n", animal->name);
	printf("age: %u\n", animal->age);
	printf("location: %s\n", animal->location);
}

animal_t *create_animal(char *name, unsigned int age, char *location) {
	animal_t *new_animal;

	new_animal = malloc(sizeof(*new_animal));
	if (!new_animal) {
		return (NULL);
	}

	new_animal->name = name;
	new_animal->age = age;
	new_animal->location = location;
	return (new_animal);
}
