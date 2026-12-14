/* \fr3\source\database\db_engin.c - engine database, read from cars\engdata.
   Original range 0x520e20-0x5213d7. Not in FR2: names ours, in the style of db_gearb.c. */

#include <string.h>
#include <math.h>

#define ENGINE_MEMORY_POOL 13
#define FILE_TAG_APPLICATION_DATABASE 2
#define NUMBER_OF_APPLICATION_FILE_TAGS 0x16b
#define DATABASE_NAME_LENGTH 20
#define NUMBER_OF_TORQUE_VALUES 18

/* system tags (negative) */
#define FILE_TAG_TYPE -14
#define FILE_TAG_END -11

/* application tags */
#define FILE_TAG_ACCELERATOR_SPEED 1
#define FILE_TAG_ASPIRATION_TYPE 16
#define FILE_TAG_CAPACITY 55
#define FILE_TAG_ENGINE_BRAKING 127
#define FILE_TAG_FLYWHEEL_MASS 135
#define FILE_TAG_FLYWHEEL_RADIUS 136
#define FILE_TAG_FUEL_CUTOFF 138
#define FILE_TAG_INHERIT_TYPE 156
#define FILE_TAG_LOCATION_TYPE 165
#define FILE_TAG_MAX_AIRFLOW 171
#define FILE_TAG_MAX_DELTA_FUELFLOW 173
#define FILE_TAG_MAX_FUELFLOW 174
#define FILE_TAG_MAX_RPM 176
#define FILE_TAG_MAX_TURBO_PRESSURE 177
#define FILE_TAG_NUMBER_OF_CYLINDERS 198
#define FILE_TAG_NUMBER_OF_TURBOS 200
#define FILE_TAG_ROUGHNESS 228
#define FILE_TAG_TICKOVER_RPM 274
#define FILE_TAG_TORQUE_ARRAY 280
#define FILE_TAG_TORQUE_MODIFIER 281
#define FILE_TAG_TURBO_MASS 347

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

typedef struct DATABASE_ENGINE_STRUCT
{
	char name[DATABASE_NAME_LENGTH];
	char location_type;
	struct DATABASE_ENGINE_STRUCT *inherit_engine;
	float fuel_cutoff;
	float engine_braking;
	float torque_modifier;
	float roughness;
	float peak_power_rpm;
	float max_rpm;
	float capacity;
	float tickover_rpm;
	float torque_array[NUMBER_OF_TORQUE_VALUES];
	float max_turbo_pressure;
	float flywheel_mass;
	float flywheel_radius;
	float accelerator_speed;
	char number_of_turbos;
	char number_of_cylinders;
	int aspiration_type;
	float max_airflow;
	float turbo_mass;
	float one_over_turbo_mass;
	float max_fuelflow;
	float max_delta_fuelflow;
} DATABASE_ENGINE_STRUCT;

typedef DATABASE_ENGINE_STRUCT DATABASE_ENGINE;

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
extern int get_next_file_int(TAG_MEMORY_FILE *file_ptr);
extern int get_next_file_string(TAG_MEMORY_FILE *file_ptr, char *buffer, int size);
extern int get_next_file_enum(TAG_MEMORY_FILE *file_ptr, char **enum_strings, int last_enum);
extern char *application_file_tags[];

void destroy_engine_database_element(void *engine_data_ptr);
void copy_engine_data(DATABASE_ENGINE *current_engine, DATABASE_ENGINE *inherit_engine);
DATABASE_ENGINE *get_database_engine_data(char *name);

char *aspiration_type_names[] =
{
	"NORMAL",
	"TURBO",
	"SUPER_CHARGER",
	"NUM_ASPIRATION_TYPES"
};

char *engine_location_type_names[] =
{
	"FRONT",
	"MID",
	"REAR",
	"NUM_ENGINE_LOCATION_TYPES"
};

LINKED_LIST *new_engine_database = NULL;

// FUNCTION: 0x520e20
void initialise_engine_database(void)
{
	TAG_MEMORY_FILE *file_ptr;
	int tag;
	DATABASE_ENGINE *current_engine;
	DATABASE_ENGINE *inherit_engine;
	float rpm;
	int index;
	float power;
	float max_power;
	int number_of_torque_values;
	float torque_rpm;
	LINKED_LIST_ELEMENT *new_element;
	char inherit_name[DATABASE_NAME_LENGTH];
	int loop;

	new_engine_database = create_linked_list("Engine Database", sizeof(DATABASE_ENGINE), destroy_engine_database_element,
		0, 0, 0, 0);
	index = 0;
	current_engine = NULL;
	file_ptr = load_game_tag_memory_file(ENGINE_MEMORY_POOL, "cars\\engdata", 0, application_file_tags,
		NUMBER_OF_APPLICATION_FILE_TAGS);
	if (file_ptr)
	{
		while (1)
		{
			tag = get_next_file_tag(file_ptr, FILE_TAG_APPLICATION_DATABASE);
			switch (tag)
			{
				case FILE_TAG_ACCELERATOR_SPEED:
					current_engine->accelerator_speed = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_ASPIRATION_TYPE:
					current_engine->aspiration_type = get_next_file_enum(file_ptr, aspiration_type_names, 3);
					break;
				case FILE_TAG_CAPACITY:
					current_engine->capacity = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_ENGINE_BRAKING:
					current_engine->engine_braking = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_FLYWHEEL_MASS:
					current_engine->flywheel_mass = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_FLYWHEEL_RADIUS:
					current_engine->flywheel_radius = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_FUEL_CUTOFF:
					current_engine->fuel_cutoff = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_INHERIT_TYPE:
					get_next_file_string(file_ptr, inherit_name, DATABASE_NAME_LENGTH);
					inherit_engine = get_database_engine_data(inherit_name);
					copy_engine_data(current_engine, inherit_engine);
					current_engine->inherit_engine = inherit_engine;
					break;
				case FILE_TAG_LOCATION_TYPE:
					current_engine->location_type = get_next_file_enum(file_ptr, engine_location_type_names, 3);
					break;
				case FILE_TAG_MAX_AIRFLOW:
					current_engine->max_airflow = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_MAX_DELTA_FUELFLOW:
					current_engine->max_delta_fuelflow = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_MAX_FUELFLOW:
					current_engine->max_fuelflow = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_MAX_RPM:
					current_engine->max_rpm = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_MAX_TURBO_PRESSURE:
					current_engine->max_turbo_pressure = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_NUMBER_OF_CYLINDERS:
					current_engine->number_of_cylinders = get_next_file_int(file_ptr);
					break;
				case FILE_TAG_NUMBER_OF_TURBOS:
					current_engine->number_of_turbos = get_next_file_int(file_ptr);
					break;
				case FILE_TAG_ROUGHNESS:
					current_engine->roughness = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_TICKOVER_RPM:
					current_engine->tickover_rpm = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_TORQUE_ARRAY:
					memset(current_engine->torque_array, 0, sizeof(current_engine->torque_array));
					number_of_torque_values = (current_engine->max_rpm + 250.0f) * 0.001f;
					number_of_torque_values++;
					for (loop = 0; loop < number_of_torque_values; loop++)
					{
						torque_rpm = get_next_file_float(file_ptr); /* the rpm column is skipped */
						torque_rpm = get_next_file_float(file_ptr);
						current_engine->torque_array[loop] = torque_rpm;
					}
					max_power = 0;
					for (rpm = 0.0f; rpm < current_engine->max_rpm; rpm += 500.0f)
					{
						power = rpm * current_engine->torque_array[(int)((rpm + 5.0f) * 0.001f)] * 0.00019040366f;
						if (max_power < power)
						{
							max_power = power;
							current_engine->peak_power_rpm = rpm;
						}
					}
					if ((float)fabs(current_engine->peak_power_rpm - current_engine->max_rpm) < 1500.0f)
						current_engine->peak_power_rpm = current_engine->max_rpm - 1500.0f;
					break;
				case FILE_TAG_TORQUE_MODIFIER:
					current_engine->torque_modifier = get_next_file_float(file_ptr);
					break;
				case FILE_TAG_TURBO_MASS:
					current_engine->turbo_mass = get_next_file_float(file_ptr);
					if (current_engine->turbo_mass != 0.0f)
						current_engine->one_over_turbo_mass = 1.0f / current_engine->turbo_mass;
					else
						current_engine->one_over_turbo_mass = 1.0f;
					break;
				case FILE_TAG_TYPE:
					new_element = create_linked_list_element(new_engine_database, index, 0, 0);
					insert_linked_list_element_into_linked_list(new_element, new_engine_database, NULL);
					current_engine = (DATABASE_ENGINE *)(new_element + 1);
					get_next_file_string(file_ptr, current_engine->name, DATABASE_NAME_LENGTH);
					index++;
					break;
				case FILE_TAG_END:
					close_game_tag_memory_file(ENGINE_MEMORY_POOL, file_ptr);
					set_linked_list_allowed_to_edit_flag(new_engine_database, 0);
					return;
				default:
#line 416 "\fr3\source\database\db_engin.c"
					set_error_location(__FILE__, __LINE__, 0); error_printf("DB_ENGINE: unknown data file tag %d", tag);
					break;
			}
		}
	}
}

// FUNCTION: 0x521290
void deinitialise_engine_database(void)
{
	destroy_linked_list(new_engine_database);
}

// FUNCTION: 0x5212a0
void destroy_engine_database_element(void *engine_data_ptr)
{
}

// FUNCTION: 0x5212b0
void copy_engine_data(DATABASE_ENGINE *current_engine, DATABASE_ENGINE *inherit_engine)
{
	current_engine->location_type = inherit_engine->location_type;
	current_engine->fuel_cutoff = inherit_engine->fuel_cutoff;
	current_engine->engine_braking = inherit_engine->engine_braking;
	current_engine->torque_modifier = inherit_engine->torque_modifier;
	current_engine->roughness = inherit_engine->roughness;
	current_engine->peak_power_rpm = inherit_engine->peak_power_rpm;
	current_engine->max_rpm = inherit_engine->max_rpm;
	current_engine->capacity = inherit_engine->capacity;
	current_engine->tickover_rpm = inherit_engine->tickover_rpm;
	memcpy(current_engine->torque_array, inherit_engine->torque_array, sizeof(current_engine->torque_array));
	current_engine->max_turbo_pressure = inherit_engine->max_turbo_pressure;
	current_engine->flywheel_mass = inherit_engine->flywheel_mass;
	current_engine->flywheel_radius = inherit_engine->flywheel_radius;
	current_engine->accelerator_speed = inherit_engine->accelerator_speed;
	current_engine->number_of_turbos = inherit_engine->number_of_turbos;
	current_engine->number_of_cylinders = inherit_engine->number_of_cylinders;
	current_engine->aspiration_type = inherit_engine->aspiration_type;
	current_engine->max_airflow = inherit_engine->max_airflow;
	current_engine->turbo_mass = inherit_engine->turbo_mass;
	current_engine->one_over_turbo_mass = inherit_engine->one_over_turbo_mass;
	current_engine->max_fuelflow = inherit_engine->max_fuelflow;
	current_engine->max_delta_fuelflow = inherit_engine->max_delta_fuelflow;
}

// FUNCTION: 0x5213a0
DATABASE_ENGINE *get_database_engine_data(char *name)
{
	LINKED_LIST_ELEMENT *list_element;
	DATABASE_ENGINE *engine_data;

	for (list_element = new_engine_database->first_element; list_element; list_element = list_element->next)
	{
		engine_data = (DATABASE_ENGINE *)(list_element + 1);
		if (!stricmp(engine_data->name, name))
			return engine_data;
	}
	return NULL;
}
