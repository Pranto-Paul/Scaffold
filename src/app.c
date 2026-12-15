#include "app.h"

void app_init(Application *app)
{
    // Initialize the entire application structure
    *app = (Application){0};

    // Initialize ID generators
    app->next_management_id = 1;
    app->next_record_id = 1;
}