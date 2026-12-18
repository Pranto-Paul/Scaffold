#include <stdio.h>

#include "management.h"
/*
    Creating custom management like Student, Patient etc.
*/
int management_create(Application *app)
{
    // Check management capacity
    if (app->management_count >= MAX_MANAGEMENTS){
        printf("Maximum management limit reached.\n");
        return 0;
    }

    Management *management =
        &app->management[app->management_count];



    // Generate management  ID
    management->id = app->next_management_id++;

    // Get management's   name
    printf("Enter management name: ");
    scanf(" %49[^\n]", management->name);

    // Get number of fieldss
    printf("Enter number of fields: ");
    scanf("%d", &management->field_count);

    if (management->field_count < 1 ||
        management->field_count > MAX_FIELDS){
        printf("Invalid number of fields.\n");
        return 0;
    }

    // Get field names
    for (int i = 0; i < management->field_count; i++){
        printf("Enter field %d name: ", i + 1);
        scanf(" %49[^\n]", management->fields[i]);
    }

    // Initialize record counts
    management->record_count = 0;

    // Update management count
    app->management_count++;



    printf("\nManagement created successfully!\n");
    printf("Management ID: %d\n", management->id);

    return 1;
}



/*
    List of all management inside application will be printed
*/


int management_list(const Application *app){
    int total_fields = 0;
    int total_records = 0;

    if (app->management_count == 0){
        printf("\nSorry! No management types available\n");
        printf("\n========== SUMMARY ==========\n");
        printf("Total managements: 0\n");
        printf("Total fields: 0\n");
        printf("Total records: 0\n");
        return 0;
    }

    printf("\n========== MANAGEMENT LIST ==========\n");

    for (int i = 0; i < app->management_count; i++){
        const Management *management = &app->management[i];

        printf("\nManagement ID: %d\n", management->id);
        printf("Management Name: %s\n",management->name);

        printf("Fields:\n");

        for (int j =0; j <management->field_count; j++){
            printf("  %d. %s\n", j + 1,management->fields[j]);
        }

        printf("Total Records: %d\n", management->record_count);
        printf("-------------------------------------\n");

        total_fields += management->field_count;
        total_records += management->record_count;
    }

    printf("\n========== SUMMARY ==========\n");
    printf("Total managements: %d\n", app->management_count);
    printf("Total fields: %d\n", total_fields);
    printf("Total records: %d\n", total_records);

    return 1;
}