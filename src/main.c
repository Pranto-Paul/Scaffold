#include <stdio.h>

#include "app.h"
#include "management.h"

int main(void)
{
    Application app;

    app_init(&app);

    printf("=== Universal Management System ===\n");

    management_create(&app);
    management_create(&app);

    management_list(&app);

    return 0;
}