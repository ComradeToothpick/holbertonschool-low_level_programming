#include "genericlist.h"
#include "student.h"
#include "animal.h"

int main(void){
	generic_list_t student_list;
	generic_list_t animal_list;

	animal_list.print_item = print_animal;
	animal_list.head = NULL;
	student_list.print_item = print_student;
	student_list.head = NULL;

	add_generic_node(&student_list.head, create_student("christopher", 89, MAYBE));
	add_generic_node(&student_list.head, create_student("yasmin", 99, TRUE));
	add_generic_node(&student_list.head, create_student("jeffrey", 0, FALSE));
	add_generic_node(&animal_list.head, create_animal("Koko", 46, "San Francisco Zoo"));
	add_generic_node(&animal_list.head, create_animal("Rosie", 4, "Wollert"));
	add_generic_node(&animal_list.head, create_animal("Pocket", 3, "Bendigo"));
	print_generic_list(&student_list);
	print_generic_list(&animal_list);

	return (0);
}
