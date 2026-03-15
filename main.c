/*
PROGRAM: Automated Stock Order System

DESCRIPTION: Tool used to automate restaurant stock ordering for Boojum restaurants.

Features:
    - Delivery forecasting
    - Daily reporting
    - Order calculation

AUTHOR: HELENA GARCIA

DATE: 02/12/25

Refractored on 20/02/26

Refractore: 12/03/26

Test: 15/03/26

test on github 
*/

#include <stdio.h>
#include <string.h>  // Needed for Strings
#include <time.h>    // Needed for dates/times
#include <stdbool.h> // used for booleans
#include <stdlib.h>

#define FINGLASITEMS 8 // pinto beans, black beans, queso, 3 bean chill, beef, pork, chilli con carne, mock
#define DAYS 7         // days of the week
#define MENUOPTIONS 4  // Menu Options
#define LENGTHNAME 30
#define MIN_OPTION 1
#define MAX_OPTION 4

#define PASSWORD "Boojum123" // Password to enter into manager mode
#define PASSWORD_SIZE 20

// Function Signature to get the user's name
void user_credentials(char[]);

// Function Signature to get the user's name
int finglas_order_menu(void);

// Function Signature to enter current_stock
void enter_current_stock(int[], char *[]);

// Function Signature for Stock Summary
void stock_summary(char[]);

//
void view_items(char *[]);

// Function Signature for the user to input the next day delivery
void next_day_delivery(int[], char *[]);

void calculate_total(int[], int[], int[]);

void store_par(int[], char *[]);

void calculate_order(int[], int[], int[], int[]);

// Function Signature for manager mode
void manager_mode();

int main()
{
    // Variables
    char username[LENGTHNAME];

    int i = 0; // Counter
    int option_selected = 0;

    // Arrays
    char *items[FINGLASITEMS] = {"Pinto beans", "Black beans",
                                 "Beef", "Pork", "Mock Alt Pastor",
                                 "Queso", "Chilli Con Carne", "3 Bean Chilli"};

    char *days[DAYS] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"}; // days of the week

    int today_stock[FINGLASITEMS] = {0};  // Today's Delivery
    int delivery[FINGLASITEMS] = {0};     // Next Day Delivery stock
    int par[FINGLASITEMS] = {0};          // How much stock it is necessary for the day.
    int next_day_par[FINGLASITEMS] = {0}; // How much stock it is necessary for the day.

    int total_stock[FINGLASITEMS] = {0}; // Current stock + Next day delivery sotck

    int order[FINGLASITEMS] = {0}; // How much stock will be ordered.

    char today[15]; // User input for the day of the week

    time_t t = time(NULL); //// Date and time variable

    struct tm *dt = localtime(&t);

    // Menu
    printf("==========================================\n");
    printf("|           WEEKLY FINGLAS ORDER         |\n");
    printf("| DATE: %02d/%02d/%04d                       |\n", dt->tm_mday, dt->tm_mon + 1, dt->tm_year + 1900);
    printf("==========================================\n");

    manager_mode();

    // User credentials
    user_credentials(username);

    // Menu options
    option_selected = finglas_order_menu();

    // Switch to help with user interaction
    switch (option_selected)
    {
    case 1:

        if (dt->tm_wday == 5)
        { // 0 = Sunday, 5 = Friday
            printf("NO ORDERS ON FRIDAY!\nENJOY YOUR SHIFT\n");
            break;
        }

        printf("============================================\n");
        printf("|                   PLACE AN ORDER         |\n");
        printf("============================================\n");
        enter_current_stock(today_stock, items);

        printf("============================================\n");
        printf("| ENTER TOMORROW'S DELIVER\n");
        // For loop to get user input for delivery of next day
        next_day_delivery(delivery, items);

        calculate_total(today_stock, delivery, total_stock);

        // Par for the next day
        printf("============================================\n");
        printf("| ENTER PAR'S FOR TOMORROW\n");
        store_par(par, items);

        printf("============================================\n");
        printf("| ENTER PAR'S FOR THE DAY AFTER TOMORROW\n");
        calculate_order(order, next_day_par, par, total_stock);

        // STOCK SUMMARY
        stock_summary(username);

        for (i = 0; i < FINGLASITEMS; i++)
        {
            printf("#%d: %-18s | %13d | %13d | %8d | %6d | %6d |\n", i + 1, items[i], today_stock[i], delivery[i], total_stock[i], par[i], order[i]);
        } // end for loop
        printf("=================================================================================\n");

        break;
    case 2:
        printf("2. View Finglas Items\n\n");
        view_items(items);
        printf("\n");

        break;
    case 3:
        printf("3. Help\n");
        break;
    case 4:
        printf("4. Exit\n");
        break;
    default:
        printf("\nINVALID OPTION!\n\n");
        break;
    }

    return 0;
} // end main()

//
void manager_mode()
{

    char pass[PASSWORD_SIZE];

    printf("Enter manager password to edit: ");
    fgets(pass, PASSWORD_SIZE, stdin);

    if (strcmp(pass, PASSWORD) == 0)
    {
        printf("Access granted.\n");
        printf("1. Edit Pars\n");
        printf("2. Edit Items\n");
        printf("3. View Reports\n");
    }
    else
    {
        printf("Access denied.\n");
    }

} // end manager_mode()

void user_credentials(char user_name[])
{

    // User credentials
    printf("============================================\n");
    printf("|                  USER LOGIN              |\n");
    printf("============================================\n");
    printf("|   Enter your name: ");

    fgets(user_name, LENGTHNAME, stdin);
    user_name[strcspn(user_name, "\n")] = '\0';

    printf("\n============================================\n\n");
} // end user_credentials()

int finglas_order_menu(void)
{

    int option = 0;

    do
    {
        // Menu options
        printf("============================================\n");
        printf("|                   MAIN MENU              |\n");
        printf("============================================\n");

        printf("| 1. Place an order                        |\n");
        printf("| 2. View Finglas Items                    |\n");
        printf("| 3. Help                                  |\n");
        printf("| 4. Exit                                  |\n");
        printf("| Option (%d - %d): ", MIN_OPTION, MAX_OPTION);
        scanf("%d", &option);

        printf("============================================\n\n");

        // User validation
        if (option < MIN_OPTION || option > MAX_OPTION)
        {
            printf("Invalid option! Please enter a number option between %d and %d.\n\n", MIN_OPTION, MAX_OPTION);
        }

    } while (option < MIN_OPTION || option > MAX_OPTION);

    return option;
} // end finglas_order_menu()

void stock_summary(char user_name[])
{

    time_t t = time(NULL); //// Date and time variable

    struct tm *dt = localtime(&t);

    printf("=================================================================================\n");
    printf("|                                  STOCK SUMMARY                                |\n");
    printf("| Order completed by: %-22s            DATE: %02d/%02d/%04d\n", user_name, dt->tm_mday, dt->tm_mon + 1, dt->tm_year + 1900);
    printf("=================================================================================\n");
    printf("|      ITEM         | CURRENT STOCK | TOMORROW'S DELIVERY | TOTAL | PAR | ORDER| \n");
    printf("| %-22s | %13s | %13s | %8s | %6s | %6s |\n",
           "ITEM", "CURRENT STOCK", "DELIVERY", "TOTAL", "PAR", "ORDER");

} // end stock_summary()

void enter_current_stock(int today_stock[], char *items[])
{

    printf("|     Enter current stock for each item:    |\n");
    // For loop to get user input for current stock
    for (int i = 0; i < FINGLASITEMS; i++)
    {
        printf("#%d: %s |   ", i + 1, items[i]);
        scanf("%d", &today_stock[i]);
    } // end for loop

} // end enter_current_stock()

void view_items(char *items[])
{

    printf("============================================\n");
    for (int i = 0; i < FINGLASITEMS; i++)
    {
        printf("#%d: %s\n", i + 1, items[i]);

    } // end for loop

} // end view_items()

void next_day_delivery(int delivery[], char *items[])
{

    // For loop to get user input for delivery of next day
    for (int i = 0; i < FINGLASITEMS; i++)
    {
        printf("#%d: %s | ", i + 1, items[i]);
        scanf("%d", &delivery[i]);

    } // end for loop

} // end next_day_delivery()

void calculate_total(int today_stock[], int delivery[], int total_stock[])
{

    for (int i = 0; i < FINGLASITEMS; i++)
    {
        total_stock[i] = today_stock[i] + delivery[i];
    }
}

void store_par(int par[], char *items[])
{

    for (int i = 0; i < FINGLASITEMS; i++)
    {
        printf("#%d: %s |   ", i + 1, items[i]);
        // How much will the store use tomorrow
        scanf("%d", &par[i]);

    } // end for loop
}

void calculate_order(int order[], int next_day_par[], int par[], int total_stock[])
{

    for (int i = 0; i < FINGLASITEMS; i++)
    {
        // Calculate order (for tomorrow + next day)
        order[i] = (next_day_par[i] + par[i]) - total_stock[i];

        // User validation. No negative orders
        if (order[i] < 0)
        {

            order[i] = 0;
        } // end if
    } // end for
} // end calculate_order()
