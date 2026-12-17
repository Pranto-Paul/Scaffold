#include <stdio.h>

#include "app.h"
#include "management.h"
#include "record.h"

int main(void)
{
    Application app;

    app_init(&app);

    management_create(&app);

    record_create(&app, 1);
    record_create(&app, 1);

    record_list(&app, 1);

    return 0;
}