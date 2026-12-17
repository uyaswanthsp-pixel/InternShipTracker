
#include <stdio.h>
#include "application.h"

int main(void)
{
    int choice;
    int inputResult;
    int ch;

    do
    {
        printf("\n====================================\n");
        printf("          INTERNTRACK SYSTEM        \n");
        printf("   Internship Application Manager   \n");
        printf("====================================\n");

        printf("1. Add Internship Application\n");
        printf("2. View All Applications\n");
        printf("3. Search Application\n");
        printf("4. Update Application Status\n");
        printf("5. Delete Application\n");
        printf("6. Sort Applications\n");
        printf("7. View Statistics\n");
        printf("8. Exit\n");

        printf("\nEnter your choice: ");

        inputResult = scanf("%d", &choice);

        if (inputResult != 1)
        {
            printf("\nInvalid input! Please enter a number.\n");

            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Clear invalid input */
            }

            continue;
        }

        /* Clear the remaining input line */
        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            /* Clear input buffer */
        }

        switch (choice)
        {
            case 1:
                addApplication();
                break;

            case 2:
                viewApplications();
                break;

            case 3:
                searchApplication();
                break;

            case 4:
                updateApplication();
                break;

            case 5:
                deleteApplication();
                break;

            case 6:
                sortApplications();
                break;

            case 7:
                showStatistics();
                break;

            case 8:
                printf("\nThank you for using InternTrack!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 8);

    return 0;
}