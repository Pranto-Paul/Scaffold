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