#include <stdio.h>
#include "app.h"

int main(void){
    Application app;

    app_init(&app);

    printf("Universal Management System\n");
    printf("---------------------------\n");

    printf("Management count: %d\n", app.management_count);
    printf("Next management ID: %d\n", app.next_management_id);
    printf("Next record ID: %d\n", app.next_record_id);

    return 0;
}