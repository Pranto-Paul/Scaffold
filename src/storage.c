#include <errno.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#include <windows.h>
#define DATA_FILE "data\\scaffold.dat"
#define TEMP_FILE "data\\scaffold.tmp"
#else
#include <sys/stat.h>
#define DATA_FILE "data/scaffold.dat"
#define TEMP_FILE "data/scaffold.tmp"
#endif

#include "storage.h"

#define DATA_DIRECTORY "data"
#define FILE_VERSION 1

static const char FILE_MAGIC[] = "SCAFFOLD";

static int create_data_directory(void)
{
#ifdef _WIN32
    if (_mkdir(DATA_DIRECTORY) == 0)
#else
    if (mkdir(DATA_DIRECTORY, 0777) == 0)
#endif
        return 1;

    return errno == EEXIST;
}

static int replace_save_file(void)
{
#ifdef _WIN32
    return MoveFileExA(TEMP_FILE, DATA_FILE,
                       MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    return rename(TEMP_FILE, DATA_FILE) == 0;
#endif
}

static int valid_application(const Application *app){
    if (app->management_count < 0 ||
        app->management_count > MAX_MANAGEMENTS ||
        app->next_management_id < 1 ||
        app->next_record_id < 1)
        return 0;

    for (int i = 0; i < app->management_count; i++){
        const Management *management = &app->management[i];

        if (management->id < 1 ||
            management->id >= app->next_management_id ||
            management->field_count < 1 ||
            management->field_count > MAX_FIELDS ||
            management->record_count < 0 ||
            management->record_count > MAX_RECORDS ||
            memchr(management->name, '\0', sizeof(management->name)) == NULL)
            return 0;

        for (int j = 0; j < management->field_count; j++){
            if (memchr(management->fields[j], '\0',
                       sizeof(management->fields[j])) == NULL)
                return 0;
        }

        for (int j = 0; j < management->record_count; j++){
            const Record *record = &management->records[j];

            if (record->id < 1 || record->id >= app->next_record_id)
                return 0;

            for (int k = 0; k < management->field_count; k++){
                if (memchr(record->values[k], '\0',
                           sizeof(record->values[k])) == NULL)
                    return 0;
            }
        }
    }

    return 1;
}

int storage_save(const Application *app){
    FILE *file;
    int version = FILE_VERSION;
    int success;

    if (app == NULL || !valid_application(app) ||
        !create_data_directory())
        return 0;

    file = fopen(TEMP_FILE, "wb");
    if (file == NULL)
        return 0;

    success =
        fwrite(FILE_MAGIC, sizeof(FILE_MAGIC), 1, file) == 1 &&
        fwrite(&version, sizeof(version), 1, file) == 1 &&
        fwrite(app, sizeof(Application), 1, file) == 1;

    if (fflush(file) != 0)
        success = 0;

    if (fclose(file) != 0)
        success = 0;

    if (!success)
    {
        remove(TEMP_FILE);
        return 0;
    }

    if (!replace_save_file())
    {
        remove(TEMP_FILE);
        return 0;
    }

    return 1;
}

int storage_load(Application *app)
{
    FILE *file;
    char magic[sizeof(FILE_MAGIC)];
    int version;
    Application loaded;
    int success;

    if (app == NULL)
        return 0;

    file = fopen(DATA_FILE, "rb");
    if (file == NULL)
        return errno == ENOENT;

    success =
        fread(magic, sizeof(magic), 1, file) == 1 &&
        fread(&version, sizeof(version), 1, file) == 1 &&
        fread(&loaded, sizeof(Application), 1, file) == 1;

    if (success && fgetc(file) != EOF)
        success = 0;

    if (ferror(file))
        success = 0;

    if (fclose(file) != 0)
        success = 0;

    if (!success ||
        memcmp(magic, FILE_MAGIC, sizeof(FILE_MAGIC)) != 0 ||
        version != FILE_VERSION ||
        !valid_application(&loaded))
        return 0;

    *app = loaded;
    return 1;
}
