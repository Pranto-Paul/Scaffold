#include <stdio.h>

#include "app.h"
#include "management.h"

int main(void)
{
    Application app;

    app_init(&app);

    printf("=== Universal Management System ===\n\n");

    management_create(&app);

    printf("\nTotal Managements: %d\n",
           app.management_count);

    return 0;
}