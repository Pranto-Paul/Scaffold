#include <stdio.h>

#include "record.h"

// create records for each managements
int record_create(Application *app,int management_id){
    Management *management = NULL;

    // Find mAnagement by Id
    for (int i = 0; i < app->management_count; i++){
        if (app->management[i].id == management_id){
            management = &app->management[i];
            break;
        }
    }

    if (management == NULL){
        printf("Management not found.\n");
        return 0;
    }

    // Check record capacity.
    if (management->record_count >= MAX_RECORDS){
        printf("Sorry! Maximum record limit reached.\n");
        return 0;
    }

    // Get the next available record
    Record *record =
        &management->records[management->record_count];

    // Collect field values
    printf("\nCreating record for %s\n", management->name);

    for (int i = 0; i < management->field_count; i++){
        printf("Enter %s: ", management->fields[i]);

        if (scanf(" %99[^\n]", record->values[i]) != 1){
            printf("Invalid Input\n");
            return 0;
        }
    }

    // Generate globally unique ID.
    record->id = app->next_record_id++;

    // Update record count.
    management->record_count++;

    printf("\nRecord created successfully!\n");
    printf("Generated Record ID: %d\n", record->id);

    return 1;
}

/*
    Showing list of records using RECURSION
*/

static void record_list_rows(const Management *management, int index)
{
    const Record *record;

    if (index >= management->record_count)
        return;

    record = &management->records[index];
    printf("%-5d", record->id);

    for (int field_index = 0;
         field_index < management->field_count;
         field_index++){
        printf("%-20s", record->values[field_index]);
    }

    printf("\n");
    record_list_rows(management, index + 1);
}

int record_list(const Application *app, int management_id){
    const Management *management = NULL;

    // Find management by ID.
    for (int i= 0; i<app->management_count; i++){
        if (app->management[i].id == management_id){
            management = &app->management[i];
            break;
        }
    }

    if (management ==NULL){
        printf("Management not found.\n");
        return 0;
    }

    // Check whether records exist or Not
    if (management->record_count == 0){
        printf("No records available\n");
        return 0;
    }

    printf("\n========== %s RECORDS ==========\n",
           management->name);

    // Display column headingss
    printf("%-5s", "ID");

    for (int i=0; i< management->field_count;i++){
        printf("%-20s", management->fields[i]);
    }

    printf("\n");

    record_list_rows(management, 0);

    printf("=================================\n");

    return 1;
}


int record_find(const Application *app, int management_id, int record_id){
    const Management *management = NULL;
    // Find management
    for (int i = 0; i < app->management_count; i++){
        if (app->management[i].id == management_id){
            management = &app->management[i];
            break;
        }
    }

    if (management == NULL){
        printf("Management not found.\n");
        return 0;
    }

    // Find record.
    for (int i = 0; i < management->record_count;i++){
        const Record *record = &management->records[i];

        if (record->id ==record_id){
            printf("\nRecord ID: %d\n", record->id);
            for (int j = 0; j < management->field_count; j++) {
                printf("%s: %s\n",
                       management->fields[j],
                       record->values[j]);
            }
            return 1;
        }
    }

    printf("Record not found\n");
    return 0;
}


int record_update(Application *app, int management_id, int record_id){
    Management *management = NULL;

    // Find management
    for (int i = 0; i <app->management_count; i++)
    {
        if (app->management[i].id == management_id) {
            management = &app->management[i];
            break;
        }
    }

    if (management == NULL){
        printf("Management not found.\n");
        return 0;
    }
    for (int i = 0; i <management->record_count; i++)
    {
        Record *record = &management->records[i];

        if (record->id == record_id)
{
            printf("\nUpdating Record ID: %d\n", record_id);

            for (int j = 0; j < management->field_count; j++){
                printf("Enter new %s: ",management->fields[j]);

                if (scanf(" %99[^\n]", record->values[j]) != 1){
                    printf("Invalid input.\n");
                    return 0;
                }
            }
            printf("Record updated successfully.\n");
            return 1;
        }
    }

    printf("Record not found.\n");
    return 0;
}


int record_delete(Application *app, int management_id, int record_id)
{
    Management *management = NULL;

    for (int i = 0; i < app->management_count; i++) {
        if (app->management[i].id == management_id) {
            management = &app->management[i];
            break;
        }
    }

    if (management== NULL){
        printf("Management not found.\n");
        return 0;
    }

    // Find record
    for (int i = 0; i <management->record_count; i++){
        if (management->records[i].id == record_id){
            // Shift remaining records 
            for (int j = i; j <management->record_count -1; j++){
                management->records[j] = management->records[j + 1];
            }
            management->record_count--;
            printf("Record deleted successfully.\n");
            return 1;
        }
    }
    printf("Record not found.\n");
    return 0;
}