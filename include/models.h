#ifndef MODELS_H
#define MODELS_H

#define MAX_MANAGEMENTS 10
#define MAX_FIELDS 10
#define MAX_RECORDS 100

#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct
{
    int id;
    char values[MAX_FIELDS][MAX_VALUE_LENGTH];
} Record;


typedef struct
{
    int id;
    char name[MAX_NAME_LENGTH];
    int field_count;
    char fields[MAX_FIELDS][MAX_NAME_LENGTH];
    int record_count;
    Record records[MAX_RECORDS];
} Management;


typedef struct {
    int management_count;
    Management management[MAX_MANAGEMENTS];
    int next_management_id;
    int next_record_id;
} Application;

#endif