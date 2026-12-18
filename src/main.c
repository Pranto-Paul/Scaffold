#include "app.h"
#include "menu.h"

int main(void)
{
    Application app;

    app_init(&app);
    menu_run(&app);

    return 0;
}
