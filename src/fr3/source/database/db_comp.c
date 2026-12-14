/* \fr3\source\database\db_comp.c - competition database, read from comp.
   Original range 0x51fd50-0x5200a8. Not in FR2: names ours, in the style of db_gearb.c. Competition ids come from a
   counter that starts at 1, and each new competition goes after the previous one. */

#include <string.h>

#define COMPETITION_MEMORY_POOL 11
#define FILE_TAG_APPLICATION_DATABASE 2
#define NUMBER_OF_APPLICATION_FILE_TAGS 0x16b
#define NUMBER_OF_TEXT_ENUMS 0x671
#define NUMBER_OF_SPEECH_SAMPLES 0xe2
#define COMPETITION_NAME_LENGTH 32
#define COMPETITION_FILENAME_LENGTH 16
#define MAX_COMPETITION_CARS 5
#define MAX_COMPETITION_TRACKS 6

/* system tags (negative) */
#define FILE_TAG_TYPE -14
#define FILE_TAG_END -11

/* application tags */
#define FILE_TAG_CAR 56
#define FILE_TAG_CAR_TYPE 77
#define FILE_TAG_CUP_FILENAME 104
#define FILE_TAG_DIFFICULTY_LEVEL 111
#define FILE_TAG_ICON_FILENAME 153
#define FILE_TAG_NAME 190
#define FILE_TAG_SPEECH_TYPE 247
#define FILE_TAG_TRACK 283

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

typedef struct DATABASE_COMPETITION_STRUCT
{
	int id;
	char name[COMPETITION_NAME_LENGTH];
	char icon_filename[COMPETITION_FILENAME_LENGTH];
	char cup_filename[COMPETITION_FILENAME_LENGTH];
	int text;
	int car_type;
	int cars[MAX_COMPETITION_CARS];
	int tracks[MAX_COMPETITION_TRACKS];
	int number_of_cars;
	int number_of_tracks;
	int track_laps[MAX_COMPETITION_TRACKS];
	int difficulty_level;
	int track_game_types[MAX_COMPETITION_TRACKS];
	int speech_type;
} DATABASE_COMPETITION_STRUCT;

typedef DATABASE_COMPETITION_STRUCT DATABASE_COMPETITION;

extern void set_error_location(const char *file, int line, int flags);
extern void error_printf(const char *fmt, ...);

extern LINKED_LIST *create_linked_list(const char *name, int element_size, ELEMENT_DESTROY_FUNCTION element_destroy_function,
	int allowed_to_traverse, int number_of_premalloced_elements, int unused1, int unused2);
extern void destroy_linked_list(LINKED_LIST *linked_list);
extern LINKED_LIST_ELEMENT *create_linked_list_element(LINKED_LIST *linked_list, int element_id, int unused1, int unused2);
extern void insert_linked_list_element_into_linked_list(LINKED_LIST_ELEMENT *list_element, LINKED_LIST *linked_list,
	LINKED_LIST_ELEMENT *after);
extern void set_linked_list_allowed_to_edit_flag(LINKED_LIST *linked_list, int flag);
extern int get_linked_list_number_of_elements(LINKED_LIST *linked_list);

extern TAG_MEMORY_FILE *load_game_tag_memory_file(int pool, const char *filename, int file_type, char **application_enums,
	int number_of_application_enums);
extern void close_game_tag_memory_file(int pool, TAG_MEMORY_FILE *file_ptr);
extern int get_next_file_tag(TAG_MEMORY_FILE *file_ptr, int file_tag_database);
extern int get_next_file_int(TAG_MEMORY_FILE *file_ptr);
extern int get_next_file_string(TAG_MEMORY_FILE *file_ptr, char *buffer, int size);
extern int get_next_file_enum(TAG_MEMORY_FILE *file_ptr, char **enum_strings, int last_enum);
extern char *application_file_tags[];
extern wchar_t *char_to_wchar(wchar_t *wstring, unsigned char *string);
extern int get_enum_from_unicode_string(wchar_t *string, wchar_t **enum_strings, int number_of_enums);

/* lookups in db_track.c and db_car.c; names unknown yet */
extern int func_5234d0(char *name);
extern int func_51f8a0(char *name);

/* enum name tables defined elsewhere; names ours */
extern char *difficulty_level_names[];
extern char *game_type_names[];
extern char *speech_sample_names[];
extern wchar_t *text_enum_names[];

int next_competition_id = 1;
LINKED_LIST *new_competition_database = NULL;

// FUNCTION: 0x51fd50
void initialise_competition_database(void)
{
	TAG_MEMORY_FILE *file_ptr;
	int tag;
	DATABASE_COMPETITION *current_competition;
	LINKED_LIST_ELEMENT *new_element;
	LINKED_LIST_ELEMENT *last_element;
	int number_of_tracks;
	int number_of_cars;
	char buffer[256];
	wchar_t wbuffer[256];

	number_of_cars = 0;
	number_of_tracks = 0;
	new_competition_database = create_linked_list("Competition Database", sizeof(DATABASE_COMPETITION), NULL,
		0, 0, 0, 0);
	current_competition = NULL;
	last_element = NULL;
	file_ptr = load_game_tag_memory_file(COMPETITION_MEMORY_POOL, "comp", 0, application_file_tags,
		NUMBER_OF_APPLICATION_FILE_TAGS);
	while (1)
	{
		tag = get_next_file_tag(file_ptr, FILE_TAG_APPLICATION_DATABASE);
		switch (tag)
		{
			case FILE_TAG_NAME:
				new_element = create_linked_list_element(new_competition_database, next_competition_id, 0, 0);
				insert_linked_list_element_into_linked_list(new_element, new_competition_database, last_element);
				current_competition = (DATABASE_COMPETITION *)(new_element + 1);
				last_element = new_element;
				current_competition->id = next_competition_id;
				next_competition_id++;
				get_next_file_string(file_ptr, current_competition->name, COMPETITION_NAME_LENGTH);
				number_of_cars = 0;
				number_of_tracks = 0;
				break;
			case FILE_TAG_END:
				close_game_tag_memory_file(COMPETITION_MEMORY_POOL, file_ptr);
				set_linked_list_allowed_to_edit_flag(new_competition_database, 0);
				return;
			case FILE_TAG_TYPE:
				get_next_file_string(file_ptr, buffer, 256);
				char_to_wchar(wbuffer, (unsigned char *)buffer);
				current_competition->text = get_enum_from_unicode_string(wbuffer, text_enum_names, NUMBER_OF_TEXT_ENUMS);
				if (!current_competition->text)
				{
#line 144 "\fr3\source\database\db_comp.c"
					set_error_location(__FILE__, __LINE__, 0); error_printf("Can't find text enum");
				}
				break;
			case FILE_TAG_ICON_FILENAME:
				get_next_file_string(file_ptr, current_competition->icon_filename, COMPETITION_FILENAME_LENGTH);
				break;
			case FILE_TAG_CUP_FILENAME:
				get_next_file_string(file_ptr, current_competition->cup_filename, COMPETITION_FILENAME_LENGTH);
				break;
			case FILE_TAG_CAR_TYPE:
				get_next_file_string(file_ptr, buffer, 256);
				current_competition->car_type = func_51f8a0(buffer);
				break;
			case FILE_TAG_CAR:
				get_next_file_string(file_ptr, buffer, 256);
				current_competition->cars[number_of_cars] = func_51f8a0(buffer);
				number_of_cars++;
				current_competition->number_of_cars = number_of_cars;
				break;
			case FILE_TAG_TRACK:
				get_next_file_string(file_ptr, buffer, 256);
				current_competition->tracks[number_of_tracks] = func_5234d0(buffer);
				get_next_file_tag(file_ptr, FILE_TAG_APPLICATION_DATABASE);
				current_competition->track_laps[number_of_tracks] = get_next_file_int(file_ptr);
				get_next_file_tag(file_ptr, FILE_TAG_APPLICATION_DATABASE);
				current_competition->track_game_types[number_of_tracks] = get_next_file_enum(file_ptr, game_type_names, 12);
				number_of_tracks++;
				current_competition->number_of_tracks = number_of_tracks;
				break;
			case FILE_TAG_DIFFICULTY_LEVEL:
				current_competition->difficulty_level = get_next_file_enum(file_ptr, difficulty_level_names, 4);
				break;
			case FILE_TAG_SPEECH_TYPE:
				current_competition->speech_type = get_next_file_enum(file_ptr, speech_sample_names, NUMBER_OF_SPEECH_SAMPLES);
				break;
			default:
#line 259 "\fr3\source\database\db_comp.c"
				set_error_location(__FILE__, __LINE__, 0); error_printf("DB_competition: unknown data file tag %d", tag);
				break;
		}
	}
}

// FUNCTION: 0x520040
void deinitialise_competition_database(void)
{
	destroy_linked_list(new_competition_database);
}

// FUNCTION: 0x520050
LINKED_LIST *get_competition_database(void)
{
	return new_competition_database;
}

// FUNCTION: 0x520060
int get_number_of_competitions(void)
{
	return get_linked_list_number_of_elements(new_competition_database);
}

// FUNCTION: 0x520070
DATABASE_COMPETITION *get_database_competition_data(char *name)
{
	LINKED_LIST_ELEMENT *list_element;
	DATABASE_COMPETITION *competition_data;

	for (list_element = new_competition_database->first_element; list_element; list_element = list_element->next)
	{
		competition_data = (DATABASE_COMPETITION *)(list_element + 1);
		if (!stricmp(competition_data->name, name))
			return competition_data;
	}
	return NULL;
}
