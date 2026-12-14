/* \fr3\source\database\db_game.c - gameplay (game type rules) database, read from gameplay\rules.
   Original range 0x5213e0-0x521847. Not in FR2: names ours, in the style of db_gearb.c. Each entry's TYPE tag is a
   game type; the entry takes the game type's enum name as its name and the game type as its element id. */

#include <string.h>

#define GAMEPLAY_MEMORY_POOL 14
#define FILE_TAG_APPLICATION_DATABASE 2
#define NUMBER_OF_APPLICATION_FILE_TAGS 0x16b
#define NUMBER_OF_TEXT_ENUMS 0x671
#define NUMBER_OF_SPEECH_SAMPLES 0xe2
#define NUMBER_OF_GAME_TYPES 12
#define GAMEPLAY_NAME_LENGTH 32

/* system tags (negative) */
#define FILE_TAG_TYPE -14
#define FILE_TAG_END -11

/* application tags */
#define FILE_TAG_CUP_TEXT 105
#define FILE_TAG_DESCRIPTION_TEXT 108
#define FILE_TAG_HELP 150
#define FILE_TAG_HOWTO 152
#define FILE_TAG_ICON_FILENAME 153
#define FILE_TAG_INGAME_TEXT_ENUM 155
#define FILE_TAG_MAX_CARS 172
#define FILE_TAG_MAX_LAPS 175
#define FILE_TAG_MIN_CARS 178
#define FILE_TAG_MULTIPLAYER 184
#define FILE_TAG_SPEECH_TYPE 247
#define FILE_TAG_UNLOCKED 350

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

typedef struct DATABASE_GAMEPLAY_STRUCT
{
	char name[GAMEPLAY_NAME_LENGTH];
	char icon_filename[GAMEPLAY_NAME_LENGTH];
	int game_type;
	int unlocked;
	int min_cars;
	int max_cars;
	int max_laps;
	int multiplayer;
	int cup_text;
	int ingame_text;
	int help_text;
	int howto_text;
	int description_text;
	int speech_type;
} DATABASE_GAMEPLAY_STRUCT;

typedef DATABASE_GAMEPLAY_STRUCT DATABASE_GAMEPLAY;

extern void set_error_location(const char *file, int line, int flags);
extern void error_printf(const char *fmt, ...);
extern char *safe_strcpy(char *dst, int size, const char *src);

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

/* enum name tables defined elsewhere; names ours */
extern char *game_type_names[];
extern char *speech_sample_names[];
extern wchar_t *text_enum_names[];

void destroy_gameplay_database_element(void *gameplay_data_ptr);

LINKED_LIST *new_gameplay_database = NULL;

// FUNCTION: 0x5213e0
void initialise_gameplay_database(void)
{
	TAG_MEMORY_FILE *file_ptr;
	int tag;
	DATABASE_GAMEPLAY *current_gameplay;
	LINKED_LIST_ELEMENT *new_element;
	LINKED_LIST_ELEMENT *last_element;
	int game_type;
	char buffer[64];
	wchar_t wbuffer[64];

	new_gameplay_database = create_linked_list("Gameplay Database", sizeof(DATABASE_GAMEPLAY), destroy_gameplay_database_element,
		0, 0, 0, 0);
	current_gameplay = NULL;
	last_element = NULL;
	file_ptr = load_game_tag_memory_file(GAMEPLAY_MEMORY_POOL, "gameplay\\rules", 0, application_file_tags,
		NUMBER_OF_APPLICATION_FILE_TAGS);
	if (file_ptr->size)
	{
		while (1)
		{
			tag = get_next_file_tag(file_ptr, FILE_TAG_APPLICATION_DATABASE);
			switch (tag)
			{
				case FILE_TAG_TYPE:
					game_type = get_next_file_enum(file_ptr, game_type_names, NUMBER_OF_GAME_TYPES);
					new_element = create_linked_list_element(new_gameplay_database, game_type, 0, 0);
					insert_linked_list_element_into_linked_list(new_element, new_gameplay_database, last_element);
					current_gameplay = (DATABASE_GAMEPLAY *)(new_element + 1);
					safe_strcpy(current_gameplay->name, GAMEPLAY_NAME_LENGTH, game_type_names[game_type]);
					last_element = new_element;
					current_gameplay->game_type = game_type;
					break;
				case FILE_TAG_CUP_TEXT:
					get_next_file_string(file_ptr, buffer, 64);
					char_to_wchar(wbuffer, (unsigned char *)buffer);
					current_gameplay->cup_text = get_enum_from_unicode_string(wbuffer, text_enum_names, NUMBER_OF_TEXT_ENUMS);
					if (!current_gameplay->cup_text)
					{
#line 126 "\fr3\source\database\db_game.c"
						set_error_location(__FILE__, __LINE__, 0); error_printf("Can't find text enum");
					}
					break;
				case FILE_TAG_HELP:
					get_next_file_string(file_ptr, buffer, 64);
					char_to_wchar(wbuffer, (unsigned char *)buffer);
					current_gameplay->help_text = get_enum_from_unicode_string(wbuffer, text_enum_names, NUMBER_OF_TEXT_ENUMS);
					if (!current_gameplay->help_text)
					{
#line 143 "\fr3\source\database\db_game.c"
						set_error_location(__FILE__, __LINE__, 0); error_printf("Can't find text enum");
					}
					break;
				case FILE_TAG_HOWTO:
					get_next_file_string(file_ptr, buffer, 64);
					char_to_wchar(wbuffer, (unsigned char *)buffer);
					current_gameplay->howto_text = get_enum_from_unicode_string(wbuffer, text_enum_names, NUMBER_OF_TEXT_ENUMS);
					if (!current_gameplay->howto_text)
					{
#line 160 "\fr3\source\database\db_game.c"
						set_error_location(__FILE__, __LINE__, 0); error_printf("Can't find text enum");
					}
					break;
				case FILE_TAG_DESCRIPTION_TEXT:
					get_next_file_string(file_ptr, buffer, 64);
					char_to_wchar(wbuffer, (unsigned char *)buffer);
					current_gameplay->description_text = get_enum_from_unicode_string(wbuffer, text_enum_names, NUMBER_OF_TEXT_ENUMS);
					if (!current_gameplay->description_text)
					{
#line 177 "\fr3\source\database\db_game.c"
						set_error_location(__FILE__, __LINE__, 0); error_printf("Can't find text enum");
					}
					break;
				case FILE_TAG_ICON_FILENAME:
					get_next_file_string(file_ptr, current_gameplay->icon_filename, GAMEPLAY_NAME_LENGTH);
					break;
				case FILE_TAG_INGAME_TEXT_ENUM:
					get_next_file_string(file_ptr, buffer, 64);
					char_to_wchar(wbuffer, (unsigned char *)buffer);
					current_gameplay->ingame_text = get_enum_from_unicode_string(wbuffer, text_enum_names, NUMBER_OF_TEXT_ENUMS);
					if (!current_gameplay->ingame_text)
					{
#line 202 "\fr3\source\database\db_game.c"
						set_error_location(__FILE__, __LINE__, 0); error_printf("Can't find text enum");
					}
					break;
				case FILE_TAG_UNLOCKED:
					current_gameplay->unlocked = get_next_file_int(file_ptr);
					break;
				case FILE_TAG_MIN_CARS:
					current_gameplay->min_cars = get_next_file_int(file_ptr);
					break;
				case FILE_TAG_MAX_CARS:
					current_gameplay->max_cars = get_next_file_int(file_ptr);
					break;
				case FILE_TAG_MAX_LAPS:
					current_gameplay->max_laps = get_next_file_int(file_ptr);
					break;
				case FILE_TAG_MULTIPLAYER:
					current_gameplay->multiplayer = get_next_file_int(file_ptr);
					break;
				case FILE_TAG_SPEECH_TYPE:
					current_gameplay->speech_type = get_next_file_enum(file_ptr, speech_sample_names, NUMBER_OF_SPEECH_SAMPLES);
					break;
				case FILE_TAG_END:
					close_game_tag_memory_file(GAMEPLAY_MEMORY_POOL, file_ptr);
					set_linked_list_allowed_to_edit_flag(new_gameplay_database, 0);
					return;
				default:
#line 278 "\fr3\source\database\db_game.c"
					set_error_location(__FILE__, __LINE__, 0); error_printf("DB_gameplay: unknown data file tag %d", tag);
					break;
			}
		}
	}
}

// FUNCTION: 0x5217d0
void deinitialise_gameplay_database(void)
{
	destroy_linked_list(new_gameplay_database);
}

// FUNCTION: 0x5217e0
void destroy_gameplay_database_element(void *gameplay_data_ptr)
{
}

// FUNCTION: 0x5217f0
LINKED_LIST *get_gameplay_database(void)
{
	return new_gameplay_database;
}

// FUNCTION: 0x521800
int get_number_of_gameplay_types(void)
{
	return get_linked_list_number_of_elements(new_gameplay_database);
}

// FUNCTION: 0x521810
DATABASE_GAMEPLAY *get_database_gameplay_data(char *name)
{
	LINKED_LIST_ELEMENT *list_element;
	DATABASE_GAMEPLAY *gameplay_data;

	for (list_element = new_gameplay_database->first_element; list_element; list_element = list_element->next)
	{
		gameplay_data = (DATABASE_GAMEPLAY *)(list_element + 1);
		if (!stricmp(gameplay_data->name, name))
			return gameplay_data;
	}
	return NULL;
}
