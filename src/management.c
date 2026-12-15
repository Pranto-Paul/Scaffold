#include <stdio.h>

#include "management.h"
/*
    Creating custom management like Student, Patient etc.
*/
int management_create(Application *app)
{
    // Check management capacity
    if (app->management_count >= MAX_MANAGEMENTS)
    {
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
        management->field_count > MAX_FIELDS)
    {
        printf("Invalid number of fields.\n");
        return 0;
    }

    // Get field names
    for (int i = 0; i < management->field_count; i++)
    {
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