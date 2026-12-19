#include <stdio.h>

#include "app.h"
#include "menu.h"
#include "storage.h"

int main(void)
{
    Application app;

    app_init(&app);

    if (!storage_load(&app))
    {
        fprintf(stderr, "Failed to load application data.\n");
        return 1;
    }

    menu_run(&app);

    if (!storage_save(&app))
    {
        fprintf(stderr, "Failed to save application data.\n");
        return 1;
    }

    return 0;
}
