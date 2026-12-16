#include <stdio.h>

#include "app.h"
#include "management.h"
#include "record.h"

int main(void)
{
    Application app;

    app_init(&app);

    printf("=== Universal Management System ===\n");

    // Create management.
    management_create(&app);

    // Create record in management ID 1.
    record_create(&app, 1);

    // Verify stored record.
    printf("\nTotal records: %d\n",
           app.management[0].record_count);

    return 0;
}