/* \fr3\source\database\db_gearb.c - gearbox database, read from cars\geardata.
   Original range 0x521850-0x521b37. Names from FR2 (db_gearb.c); FR3 adds torque_shift to the struct. */

#include <string.h>

#define GEARBOX_MEMORY_POOL 15
#define FILE_TAG_APPLICATION_DATABASE 2
#define NUMBER_OF_APPLICATION_FILE_TAGS 0x16b
#define DATABASE_NAME_LENGTH 20

/* system tags (negative) */
#define FILE_TAG_TYPE -14
#define FILE_TAG_END -11

/* application tags */
#define FILE_TAG_ANTI_WHEELSKID 14
#define FILE_TAG_ANTI_WHEELSPIN 15
#define FILE_TAG_CLUTCH_MAX_POWER 94
#define FILE_TAG_CLUTCH_SPEED 95
#define FILE_TAG_DIFF_TYPE 109
#define FILE_TAG_DRIVE_SPLIT 118
#define FILE_TAG_DRIVE_TYPE 119
#define FILE_TAG_INHERIT_TYPE 156
#define FILE_TAG_TORQUE_SHIFT 282
#define FILE_TAG_TRANSMISSION_TYPE 345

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

struct LINKED_LIST_STRUCT
{
	int element_size;
	int number_of_elements;
	int number_of_premalloced_elements;
	char *premalloced_elements;
	LINKED_LIST_ELEMENT *first_element;
};

typedef void (*ELEMENT_DESTROY_FUNCTION)(void *data);

typedef struct
{
	int handle;
	int size;
} TAG_MEMORY_FILE;

typedef struct DATABASE_GEARBOX_STRUCT
{
	char name[DATABASE_NAME_LENGTH];
	float clutch_speed;
	float clutch_max_power;
	float torque_shift;
	float drive_split;
	int transmission_type;
	int diff_type;
	int drive_type;
	char anti_wheelspin;
	char anti_wheelskid;
} DATABASE_GEARBOX_STRUCT;

typedef DATABASE_GEARBOX_STRUCT DATABASE_GEARBOX;

extern void set_error_location(const char *file, int line, int flags);
extern void error_printf(const char *fmt, ...);

extern LINKED_LIST *create_linked_list(const char *name, int element_size, ELEMENT_DESTROY_FUNCTION element_destroy_function,
	int allowed_to_traverse, int number_of_premalloced_elements, int unused1, int unused2);
extern void destroy_linked_list(LINKED_LIST *linked_list);
extern LINKED_LIST_ELEMENT *create_linked_list_element(LINKED_LIST *linked_list, int element_id, int unused1, int unused2);
extern void insert_linked_list_element_into_linked_list(LINKED_LIST_ELEMENT *list_element, LINKED_LIST *linked_list,
	LINKED_LIST_ELEMENT *after);
extern void set_linked_list_allowed_to_edit_flag(LINKED_LIST *linked_list, int flag);

/* 0x4f79d0/0x4f79f0 wrap FR2's load_tag_memory_file/close_tag_memory_file with a game memory pool; names ours */
extern TAG_MEMORY_FILE *load_game_tag_memory_file(int pool, const char *filename, int file_type, char **application_enums,
	int number_of_application_enums);
extern void close_game_tag_memory_file(int pool, TAG_MEMORY_FILE *file_ptr);
extern int get_next_file_tag(TAG_MEMORY_FILE *file_ptr, int file_tag_database);
extern float get_next_file_float(TAG_MEMORY_FILE *file_ptr);
extern int get_next_file_string(TAG_MEMORY_FILE *file_ptr, char *buffer, int size);
extern int get_next_file_enum(TAG_MEMORY_FILE *file_ptr, char **enum_strings, int last_enum);
extern char *application_file_tags[];

void destroy_gearbox_database_element(void *gearbox_data_ptr);
DATABASE_GEARBOX *get_database_gearbox_data(char *name);
void copy_gearbox_data(DATABASE_GEARBOX *current_gearbox, DATABASE_GEARBOX *inherit_gearbox);

char *gearbox_type_names[] =
{
	"GEARBOX_TYPE_INVALID",
	"GEARBOX_TYPE_COUPE_49",
	"GEARBOX_TYPE_FOCUS_SVT",
	"GEARBOX_TYPE_OFFROAD",
	"GEARBOX_TYPE_ROAD",
	"GEARBOX_TYPE_TRACK",
	"NUM_GEARBOX_TYPES"
};

char *transmission_type_names[] =
{
	"NONE",
	"AUTOMATIC",
	"MANUAL",
	"NUM_TRANSMISSION_TYPES"
};

char *drive_type_names[] =
{
	"NONE",
	"FRONT_WHEELS",
	"REAR_WHEELS",
	"ALL_WHEELS",
	"NUM_DRIVE_TYPES"
};

char *diff_type_names[] =
{
	"NONE",
	"LOCKED",
	"TORSON",
	"QUAIFE",
	"NUM_DIFF_TYPES"
};

LINKED_LIST *new_gearbox_database = NULL;

// FUNCTION: 0x521850
void initialise_gearbox_database(void)
{
	TAG_MEMORY_FILE *file_ptr;
	int tag;
	DATABASE_GEARBOX *current_gearbox;
	int index;
	LINKED_LIST_ELEMENT *new_element;
	char inherit_name[DATABASE_NAME_LENGTH];

	new_gearbox_database = create_linked_list("Gearbox Database", sizeof(DATABASE_GEARBOX), destroy_gearbox_database_element,
		0, 0, 0, 0);
	index = 0;
	current_gearbox = NULL;
	file_ptr = load_game_tag_memory_file(GEARBOX_MEMORY_POOL, "cars\\geardata", 0, application_file_tags,
		NUMBER_OF_APPLICATION_FILE_TAGS);
	if (file_ptr->size)
	{
		while (1)
		{
			tag = get_next_file_tag(file_ptr, FILE_TAG_APPLICATION_DATABASE);
			switch (tag)
			{
				case FILE_TAG_TYPE:
					new_element = create_linked_list_element(new_gearbox_database, index, 0, 0);
					insert_linked_list_element_into_linked_list(new_element, new_gearbox_database, NULL);
					current_gearbox = (DATABASE_GEARBOX *)(new_element + 1);
					get_next_file_string(file_ptr, current_gearbox->name, DATABASE_NAME_LENGTH);
					index++;
					break;
				case FILE_TAG_END:
					close_game_tag_memory_file(GEARBOX_MEMORY_POOL, file_ptr);
					set_linked_list_allowed_to_edit_flag(new_gearbox_database, 0);
					return;
				case FILE_TAG_INHERIT_TYPE:
					get_next_file_string(file_ptr, inherit_name, DATABASE_NAME_LENGTH);
					copy_gearbox_data(current_gearbox, get_database_gearbox_data(inherit_name));
					break;
				case FILE_TAG_CLUTCH_SPEED:
					current_gearbox->clutch_speed = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_CLUTCH_MAX_POWER:
					current_gearbox->clutch_max_power = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_TORQUE_SHIFT:
					current_gearbox->torque_shift = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_DRIVE_SPLIT:
					current_gearbox->drive_split = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_TRANSMISSION_TYPE:
					current_gearbox->transmission_type = get_next_file_enum(file_ptr, transmission_type_names, 4);
					break;
				case FILE_TAG_DIFF_TYPE:
					current_gearbox->diff_type = get_next_file_enum(file_ptr, diff_type_names, 4);
					break;
				case FILE_TAG_DRIVE_TYPE:
					current_gearbox->drive_type = get_next_file_enum(file_ptr, drive_type_names, 4);
					break;
				case FILE_TAG_ANTI_WHEELSPIN:
					current_gearbox->anti_wheelspin = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_ANTI_WHEELSKID:
					current_gearbox->anti_wheelskid = get_next_file_float(file_ptr);
					break;
				default:
#line 229 "\fr3\source\database\db_gearb.c"
					set_error_location(__FILE__, __LINE__, 0); error_printf("DB_GEARBOX: unknown data file tag %d", tag);
					break;
			}
		}
	}
}

// FUNCTION: 0x521a80
void deinitialise_gearbox_database(void)
{
	destroy_linked_list(new_gearbox_database);
}

// FUNCTION: 0x521a90
void destroy_gearbox_database_element(void *gearbox_data_ptr)
{
}

// FUNCTION: 0x521aa0
void copy_gearbox_data(DATABASE_GEARBOX *current_gearbox, DATABASE_GEARBOX *inherit_gearbox)
{
	current_gearbox->torque_shift = inherit_gearbox->torque_shift;
	current_gearbox->clutch_speed = inherit_gearbox->clutch_speed;
	current_gearbox->clutch_max_power = inherit_gearbox->clutch_max_power;
	current_gearbox->drive_split = inherit_gearbox->drive_split;
	current_gearbox->transmission_type = inherit_gearbox->transmission_type;
	current_gearbox->diff_type = inherit_gearbox->diff_type;
	current_gearbox->drive_type = inherit_gearbox->drive_type;
	current_gearbox->anti_wheelspin = inherit_gearbox->anti_wheelspin;
	current_gearbox->anti_wheelskid = inherit_gearbox->anti_wheelskid;
}

// FUNCTION: 0x521ae0
DATABASE_GEARBOX *get_database_gearbox_data(char *name)
{
	LINKED_LIST_ELEMENT *list_element;
	DATABASE_GEARBOX *gearbox_data;

	for (list_element = new_gearbox_database->first_element; list_element; list_element = list_element->next)
	{
		gearbox_data = (DATABASE_GEARBOX *)(list_element + 1);
		if (!stricmp(gearbox_data->name, name))
			return gearbox_data;
	}
	return NULL;
}
