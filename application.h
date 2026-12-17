#ifndef APPLICATION_H
#define APPLICATION_H

#define COMPANY_SIZE 50
#define ROLE_SIZE 50
#define DATE_SIZE 11

typedef enum
{
    APPLIED = 1,
    SHORTLISTED,
    SELECTED,
    REJECTED
} ApplicationStatus;

typedef struct
{
    int id;
    char company[COMPANY_SIZE];
    char role[ROLE_SIZE];
    double stipend;
    char deadline[DATE_SIZE];
    ApplicationStatus status;
} Internship;

int getNextId(void);
int readNonEmptyLine(const char *message, char *buffer, int size);
int isAlphabeticText(const char text[]);
int isValidDate(const char date[]);

void addApplication(void);
void viewApplications(void);
void searchApplication(void);
void updateApplication(void);
void deleteApplication(void);
void sortApplications(void);
void showStatistics(void);

#endif