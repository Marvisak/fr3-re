/* \modules5\misc\linklist.c: doubly linked lists of fixed-size elements. Header name is ours; names from FR2.
   An element's data follows its 0x20-byte header: (T *)(element + 1). */
#ifndef LINKLIST_H
#define LINKLIST_H

typedef struct LINKED_LIST_STRUCT LINKED_LIST;

typedef struct LINKED_LIST_ELEMENT_STRUCT
{
	char in_use;
	int element_id;
	LINKED_LIST *linked_list;
	struct LINKED_LIST_ELEMENT_STRUCT *prev;
	struct LINKED_LIST_ELEMENT_STRUCT *next;
	int pad[3];
} LINKED_LIST_ELEMENT;

typedef void (*ELEMENT_DESTROY_FUNCTION)(void *data);

struct LINKED_LIST_STRUCT
{
	int element_size;
	int number_of_elements;
	int number_of_premalloced_elements;
	char *premalloced_elements;
	LINKED_LIST_ELEMENT *first_element;
	ELEMENT_DESTROY_FUNCTION element_destroy_function;
	char allowed_to_edit;
	char allowed_to_traverse;
	LINKED_LIST *prev;
	LINKED_LIST *next;
};

extern LINKED_LIST *create_linked_list(const char *name, int element_size, ELEMENT_DESTROY_FUNCTION element_destroy_function,
	int allowed_to_traverse, int number_of_premalloced_elements, int unused1, int unused2);
extern void destroy_linked_list(LINKED_LIST *linked_list);
extern LINKED_LIST_ELEMENT *create_linked_list_element(LINKED_LIST *linked_list, int element_id, int unused1, int unused2);
extern void destroy_linked_list_element(LINKED_LIST_ELEMENT *list_element);
extern void insert_linked_list_element_into_linked_list(LINKED_LIST_ELEMENT *list_element, LINKED_LIST *linked_list,
	LINKED_LIST_ELEMENT *after);
extern void remove_linked_list_element_from_linked_list(LINKED_LIST_ELEMENT *list_element);
extern int get_linked_list_number_of_elements(LINKED_LIST *linked_list);
extern void set_linked_list_allowed_to_edit_flag(LINKED_LIST *linked_list, int flag);
extern LINKED_LIST_ELEMENT *get_linked_list_element_from_id(LINKED_LIST *linked_list, int element_id);

#endif
