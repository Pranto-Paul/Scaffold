#include <stdio.h>

#include "management.h"
#include "menu.h"
#include "record.h"

static int read_int(const char *prompt, int *value){
    int result;
    int ch;

    printf("%s", prompt);
    result = scanf("%d", value);

    if (result ==EOF)
        return -1;

    if (result != 1){
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
        }
        printf("Invalid input. Please enter a number.\n");
        return 0;
    }

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }

    return 1;
}

static void record_menu(Application *app, int management_id){
    int choice;
    int status;

    while (1){
        printf("\n===== RECORD MANAGEMENT =====\n");
        printf("1. Create Record\n");
        printf("2. List Records\n");
        printf("3. Find Record\n");
        printf("4. Update Record\n");
        printf("5. Delete Record\n");
        printf("0. Back to Main Menu\n");

        status = read_int("Enter choice: ", &choice);

        if (status == -1)
            return;

        if (status == 0)
            continue;

        switch (choice){
            case 1:
                record_create(app, management_id);
                break;

            case 2:
                record_list(app, management_id);
                break;

            case 3:{
                int record_id;

                if (read_int("Enter record ID: ", &record_id) == 1)
                    record_find(app, management_id, record_id);

                break;
            }

            case 4:{
                int record_id;

                if (read_int("Enter record ID: ", &record_id) == 1)
                    record_update(app, management_id, record_id);

                break;
            }

            case 5:{
                int record_id;

                if (read_int("Enter record ID: ", &record_id) == 1)
                    record_delete(app, management_id, record_id);

                break;
            }

            case 0:
                return;

            default:
                printf("Invalid menu choice.\n");
        }
    }
}

void menu_run(Application *app){
    int choice;
    int status;

    while (1){
        printf("\n========== UNIVERSAL MANAGEMENT SYSTEM ==========\n");
        printf("1. Create Management\n");
        printf("2. List Managements\n");
        printf("3. Open Management Records\n");
        printf("0. Exit\n");

        status = read_int("Enter choice: ", &choice);

        if (status == -1)
            break;

        if (status == 0)
            continue;

        switch (choice){
            case 1:
                management_create(app);
                break;

            case 2:
                management_list(app);
                break;

            case 3:
            {
                int management_id;

                if (read_int("Enter management ID: ", &management_id) == 1)
                    record_menu(app, management_id);

                break;
            }

            case 0:
                printf("Exiting Universal Management System.\n");
                return;

            default:
                printf("Invalid menu choice.\n");
        }
    }

    printf("\nApplication closed.\n");
}
