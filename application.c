#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <errno.h>
#include "application.h"

/* Find the next available application ID */
int getNextId(void)
{
    FILE *fp;
    Internship app;
    int maxId = 0;

    fp = fopen("internships.dat", "rb");

    if (fp == NULL)
        return 1;

    while (fread(&app, sizeof(Internship), 1, fp) == 1)
    {
        if (app.id > maxId)
            maxId = app.id;
    }

    fclose(fp);
    return maxId + 1;
}

/* Read text and prevent empty input */
int readNonEmptyLine(const char *message, char *buffer, int size)
{
    int ch;
    int i;
    int hasText;

    while (1)
    {
        hasText = 0;

        printf("%s", message);

        if (fgets(buffer, size, stdin) == NULL)
            return 0;

        if (strchr(buffer, '\n') == NULL)
        {
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                /* Clear extra characters */
            }
        }
        else
        {
            buffer[strcspn(buffer, "\n")] = '\0';
        }

        for (i = 0; buffer[i] != '\0'; i++)
        {
            if (!isspace((unsigned char)buffer[i]))
            {
                hasText = 1;
                break;
            }
        }

        if (hasText)
            return 1;

        printf("Input cannot be empty! Try again.\n");
    }
}

/* Validate company name and job role */
int isAlphabeticText(const char text[])
{
    int i;
    int hasLetter = 0;

    for (i = 0; text[i] != '\0'; i++)
    {
        if (isalpha((unsigned char)text[i]))
        {
            hasLetter = 1;
        }
        else if (text[i] != ' ')
        {
            return 0;
        }
    }

    return hasLetter;
}

/* Validate deadline format: YYYY-MM-DD */
int isValidDate(const char date[])
{
    int i;
    int year, month, day;
    int daysInMonth;

    if (strlen(date) != 10)
        return 0;

    if (date[4] != '-' || date[7] != '-')
        return 0;

    for (i = 0; i < 10; i++)
    {
        if (i != 4 && i != 7 &&
            !isdigit((unsigned char)date[i]))
            return 0;
    }

    if (sscanf(date, "%4d-%2d-%2d",
               &year, &month, &day) != 3)
        return 0;

    if (year < 1 || month < 1 || month > 12)
        return 0;

    daysInMonth = 31;

    if (month == 4 || month == 6 ||
        month == 9 || month == 11)
    {
        daysInMonth = 30;
    }
    else if (month == 2)
    {
        int leap = (year % 400 == 0) ||
                   (year % 4 == 0 && year % 100 != 0);

        daysInMonth = leap ? 29 : 28;
    }

    return day >= 1 && day <= daysInMonth;
}

/* Add a new internship application */
void addApplication(void)
{
    FILE *fp;
    Internship app;
    char stipendInput[50];
    char *endPtr;
    double value;

    printf("\n--- ADD INTERNSHIP APPLICATION ---\n");

    /* Company name validation */
    while (1)
    {
        if (!readNonEmptyLine("Enter company name: ",
                              app.company, COMPANY_SIZE))
            return;

        if (isAlphabeticText(app.company))
            break;

        printf("Invalid company name! Enter alphabets only.\n");
    }

    /* Job role validation */
    while (1)
    {
        if (!readNonEmptyLine("Enter job role: ",
                              app.role, ROLE_SIZE))
            return;

        if (isAlphabeticText(app.role))
            break;

        printf("Invalid job role! Enter alphabets only.\n");
    }

    /* Stipend validation */
    while (1)
    {
        printf("Enter stipend (in INR): ");

        if (fgets(stipendInput, sizeof(stipendInput), stdin) == NULL)
            return;

        errno = 0;
        value = strtod(stipendInput, &endPtr);

        while (isspace((unsigned char)*endPtr))
            endPtr++;

        if (endPtr == stipendInput ||
            (*endPtr != '\0' && *endPtr != '\n') ||
            errno == ERANGE || value < 0)
        {
            printf("Invalid stipend! Enter a valid non-negative number.\n");
            continue;
        }

        app.stipend = value;
        break;
    }

    /* Deadline validation */
    while (1)
    {
        if (!readNonEmptyLine("Enter deadline (YYYY-MM-DD): ",
                              app.deadline, DATE_SIZE))
            return;

        if (isValidDate(app.deadline))
            break;

        printf("Invalid date! Please use YYYY-MM-DD.\n");
    }

    app.id = getNextId();
    app.status = APPLIED;

    fp = fopen("internships.dat", "ab");

    if (fp == NULL)
    {
        printf("\nError opening file!\n");
        return;
    }

    if (fwrite(&app, sizeof(Internship), 1, fp) == 1)
    {
        printf("\nApplication added successfully!\n");
        printf("Your Application ID: %d\n", app.id);
    }
    else
    {
        printf("\nError saving application!\n");
    }

    fclose(fp);
}

/* View all internship applications */
void viewApplications(void)
{
    FILE *fp;
    Internship app;
    int count = 0;

    fp = fopen("internships.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo applications found!\n");
        return;
    }

    printf("\n========== ALL INTERNSHIP APPLICATIONS ==========\n");

    while (fread(&app, sizeof(Internship), 1, fp) == 1)
    {
        printf("\nApplication ID : %d\n", app.id);
        printf("Company        : %s\n", app.company);
        printf("Role           : %s\n", app.role);
        printf("Stipend        : Rs. %.2lf\n", app.stipend);
        printf("Deadline       : %s\n", app.deadline);

        printf("Status         : ");

        switch (app.status)
        {
            case APPLIED:
                printf("Applied\n");
                break;

            case SHORTLISTED:
                printf("Shortlisted\n");
                break;

            case SELECTED:
                printf("Selected\n");
                break;

            case REJECTED:
                printf("Rejected\n");
                break;

            default:
                printf("Unknown\n");
        }

        count++;
    }

    fclose(fp);

    printf("\nTotal Applications: %d\n", count);
}

/* Search application - implementation coming next */

void searchApplication(void)
{
    FILE *fp;
    Internship app;
    int choice;
    int searchId;
    int found = 0;
    char searchCompany[COMPANY_SIZE];

    printf("\n--- SEARCH INTERNSHIP APPLICATION ---\n");

    printf("1. Search by Application ID\n");
    printf("2. Search by Company Name\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    fp = fopen("internships.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo applications found!\n");
        return;
    }

    if (choice == 1)
    {
        printf("Enter Application ID: ");
        scanf("%d", &searchId);

        while (fread(&app, sizeof(Internship), 1, fp) == 1)
        {
            if (app.id == searchId)
            {
                found = 1;
                break;
            }
        }
    }
    else if (choice == 2)
    {
        printf("Enter Company Name: ");
        scanf(" %49[^\n]", searchCompany);

        while (fread(&app, sizeof(Internship), 1, fp) == 1)
        {
            if (strcmp(app.company, searchCompany) == 0)
            {
                found = 1;
                break;
            }
        }
    }
    else
    {
        printf("\nInvalid search choice!\n");
        fclose(fp);
        return;
    }

    if (found)
    {
        printf("\nApplication Found!\n");
        printf("Application ID : %d\n", app.id);
        printf("Company        : %s\n", app.company);
        printf("Role           : %s\n", app.role);
        printf("Stipend        : Rs. %.2lf\n", app.stipend);
        printf("Deadline       : %s\n", app.deadline);
    }
    else
    {
        printf("\nApplication not found!\n");
    }

    fclose(fp);
}


/* Update application status - implementation coming next */

void updateApplication(void)
{
    FILE *fp;
    Internship app;
    int searchId;
    int newStatus;
    int found = 0;

    printf("\n--- UPDATE APPLICATION STATUS ---\n");

    printf("Enter Application ID: ");
    scanf("%d", &searchId);

    fp = fopen("internships.dat", "rb+");

    if (fp == NULL)
    {
        printf("\nUnable to open application file!\n");
        return;
    }

    while (fread(&app, sizeof(Internship), 1, fp) == 1)
    {
        if (app.id == searchId)
        {
            found = 1;

            printf("\nCompany: %s\n", app.company);
            printf("Current Status: %d\n", app.status);

            printf("\nSelect New Status:\n");
            printf("1. Applied\n");
            printf("2. Shortlisted\n");
            printf("3. Selected\n");
            printf("4. Rejected\n");

            printf("Enter new status: ");
            scanf("%d", &newStatus);

            if (newStatus < APPLIED || newStatus > REJECTED)
            {
                printf("\nInvalid status!\n");
                break;
            }

            app.status = (ApplicationStatus)newStatus;

            fseek(fp, -(long)sizeof(Internship), SEEK_CUR);

            if (fwrite(&app, sizeof(Internship), 1, fp) == 1)
            {
                printf("\nApplication status updated successfully!\n");
            }
            else
            {
                printf("\nError updating application!\n");
            }

            break;
        }
    }

    if (!found)
    {
        printf("\nApplication ID not found!\n");
    }

    fclose(fp);
}


/* Delete application - implementation coming next */

void deleteApplication(void)
{
    FILE *fp, *temp;
    Internship app;
    int deleteId;
    int found = 0;

    printf("\n--- DELETE INTERNSHIP APPLICATION ---\n");

    printf("Enter Application ID to delete: ");
    scanf("%d", &deleteId);

    fp = fopen("internships.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo applications found!\n");
        return;
    }

    temp = fopen("temp.dat", "wb");

    if (temp == NULL)
    {
        printf("\nUnable to create temporary file!\n");
        fclose(fp);
        return;
    }

    while (fread(&app, sizeof(Internship), 1, fp) == 1)
    {
        if (app.id == deleteId)
        {
            found = 1;
            continue;
        }

        fwrite(&app, sizeof(Internship), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (found)
    {
        if (remove("internships.dat") != 0)
        {
            printf("\nError removing original file!\n");
            remove("temp.dat");
            return;
        }

        if (rename("temp.dat", "internships.dat") != 0)
        {
            printf("\nError replacing original file!\n");
            return;
        }

        printf("\nApplication deleted successfully!\n");
    }
    else
    {
        remove("temp.dat");
        printf("\nApplication ID not found!\n");
    }
}


/* Sort applications - implementation coming next */

/* Sort internship applications by stipend */
void sortApplications(void)
{
    FILE *fp;
    Internship apps[1000];
    Internship temp;
    int count = 0;
    int choice;
    int i, j;

    fp = fopen("internships.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo applications found!\n");
        return;
    }

    while (count < 1000 &&
           fread(&apps[count], sizeof(Internship), 1, fp) == 1)
    {
        count++;
    }

    fclose(fp);

    if (count == 0)
    {
        printf("\nNo applications available!\n");
        return;
    }

    printf("\n--- SORT INTERNSHIP APPLICATIONS ---\n");
    printf("1. Lowest to Highest Stipend\n");
    printf("2. Highest to Lowest Stipend\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    if (choice != 1 && choice != 2)
    {
        printf("\nInvalid choice!\n");
        return;
    }

    /* Bubble Sort */
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            int shouldSwap = 0;

            if (choice == 1 &&
                apps[j].stipend > apps[j + 1].stipend)
            {
                shouldSwap = 1;
            }

            if (choice == 2 &&
                apps[j].stipend < apps[j + 1].stipend)
            {
                shouldSwap = 1;
            }

            if (shouldSwap)
            {
                temp = apps[j];
                apps[j] = apps[j + 1];
                apps[j + 1] = temp;
            }
        }
    }

    printf("\n========== SORTED APPLICATIONS ==========\n");

    for (i = 0; i < count; i++)
    {
        printf("\nApplication ID : %d\n", apps[i].id);
        printf("Company        : %s\n", apps[i].company);
        printf("Role           : %s\n", apps[i].role);
        printf("Stipend        : Rs. %.2lf\n", apps[i].stipend);
    }

    printf("\nTotal Applications: %d\n", count);
}


/* Display application statistics - implementation coming next */

/* Display internship application statistics */
void showStatistics(void)
{
    FILE *fp;
    Internship app;

    int total = 0;
    int applied = 0;
    int shortlisted = 0;
    int selected = 0;
    int rejected = 0;

    double successRate;

    fp = fopen("internships.dat", "rb");

    if (fp == NULL)
    {
        printf("\nNo applications found!\n");
        return;
    }

    while (fread(&app, sizeof(Internship), 1, fp) == 1)
    {
        total++;

        switch (app.status)
        {
            case APPLIED:
                applied++;
                break;

            case SHORTLISTED:
                shortlisted++;
                break;

            case SELECTED:
                selected++;
                break;

            case REJECTED:
                rejected++;
                break;

            default:
                break;
        }
    }

    fclose(fp);

    if (total == 0)
    {
        printf("\nNo applications available!\n");
        return;
    }

    successRate = ((double)selected / total) * 100.0;

    printf("\n====================================\n");
    printf("       INTERNTRACK STATISTICS       \n");
    printf("====================================\n");

    printf("\nTotal Applications : %d\n", total);
    printf("Applied            : %d\n", applied);
    printf("Shortlisted        : %d\n", shortlisted);
    printf("Selected           : %d\n", selected);
    printf("Rejected           : %d\n", rejected);

    printf("\nSelection Rate     : %.2lf%%\n", successRate);

    printf("\n====================================\n");
}
