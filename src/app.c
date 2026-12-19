#include "app.h"

void app_init(Application *app)
{
    *app = (Application){0};

    app->next_management_id = 1;
    app->next_record_id = 1;
}