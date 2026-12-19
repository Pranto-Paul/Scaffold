#include <stdio.h>
#include <string.h>

#include "management.h"
#include "menu.h"
#include "record.h"
#include "storage.h"

#define ADMIN_PASSWORD "admin"

static void save_after_change(const Application *app){
    if (!storage_save(app))
        fprintf(stderr, "Failed to save application data.\n");
}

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
        printf("0. Back to User Menu\n");

        status = read_int("Enter choice: ", &choice);

        if (status == -1)
            return;

        if (status == 0)
            continue;

        switch (choice){
            case 1:
                if (record_create(app, management_id) == 1)
                    save_after_change(app);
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
                {
                    if (record_update(app, management_id, record_id) == 1)
                        save_after_change(app);
                }

                break;
            }

            case 5:{
                int record_id;

                if (read_int("Enter record ID: ", &record_id) == 1){
                    if (record_delete(app, management_id, record_id) == 1)
                        save_after_change(app);
                }

                break;
            }

            case 0:
                return;

            default:
                printf("Invalid menu choice.\n");
        }
    }
}

static int admin_login(void){
    char password[50];

    printf("Enter admin password: ");

    if (fgets(password, sizeof(password), stdin) == NULL)
        return -1;

    password[strcspn(password, "\n")] = '\0';

    if (strcmp(password, ADMIN_PASSWORD) != 0)
    {
        printf("Incorrect password. Admin access denied.\n");
        return 0;
    }

    return 1;
}

static void admin_menu(Application *app)
{
    int choice;
    int status;

    while (1)
    {
        printf("\n========== ADMIN MENU ==========\n");
        printf("1. Create Management\n");
        printf("2. List Managements\n");
        printf("0. Back to Role Menu\n");

        status = read_int("Enter choice: ", &choice);

        if (status == -1)
            return;

        if (status == 0)
            continue;

        switch (choice)
        {
            case 1:
                if (management_create(app) == 1)
                    save_after_change(app);
                break;

            case 2:
                management_list(app);
                break;

            case 0:
                return;

            default:
                printf("Invalid menu choice.\n");
        }
    }
}

static void user_menu(Application *app){
    int choice;
    int status;

    while (1)
    {
        printf("\n========== USER MENU ==========\n");
        printf("1. List Managements\n");
        printf("2. Open Management Records\n");
        printf("0. Back to Role Menu\n");

        status = read_int("Enter choice: ", &choice);

        if (status == -1)
            return;

        if (status == 0)
            continue;

        switch (choice)
        {
            case 1:
                management_list(app);
                break;

            case 2:
            {
                int management_id;

                if (app->management_count == 0){
                    printf("No managements available. Ask an admin to create one.\n");
                    break;
                }

                management_list(app);
                if (read_int("Enter management ID: ", &management_id) == 1)
                    record_menu(app, management_id);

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
        printf("1. Admin\n");
        printf("2. User\n");
        printf("0. Exit\n");

        status = read_int("Enter choice: ", &choice);

        if (status == -1)
            break;

        if (status == 0)
            continue;

        switch (choice){
            case 1:
                status = admin_login();
                if (status == 1)
                    admin_menu(app);
                else if (status == -1)
                    return;
                break;

            case 2:
                user_menu(app);
                break;

            case 0:
                printf("Exiting Universal Management System.\n");
                return;

            default:
                printf("Invalid menu choice.\n");
        }
    }

    printf("\nApplication closed.\n");
}
