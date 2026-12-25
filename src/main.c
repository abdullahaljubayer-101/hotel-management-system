#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GUEST_FILE "data/guests.txt"
#define TEMP_FILE "data/guests.tmp"

#define NID_LENGTH 10
#define PHONE_LENGTH 11
#define NAME_MAX_LENGTH 20
#define LINE_SIZE 100
#define STAFF_COUNT 3

struct user
{
    char username[20];
    char password[20];
};

// Demo staff accounts.
struct user staff[STAFF_COUNT] = {{"manager", "Manager@123"},
                                  {"reception", "Reception@123"},
                                  {"nightdesk", "Nightdesk@123"}};

int menuDriven(void);
int login(void);
void checkIn(void);
void checkOut(void);
void displayData(void);

void readLine(const char *prompt, char *text, int size);
void readNID(char *NIDno);
void readDate(const char *prompt, char *date);
bool isAllDigits(const char *text, size_t length);
bool isValidDate(const char *date);
int dateToNumber(const char *date);
bool isCheckedIn(const char *NIDno);

int main(void)
{
    while (1)
    {
        int isLogin = login();

        if (isLogin != -1)
        {
            printf("\nLogin Successful.\n");
            printf("Welcome Back \"%s\"\n\n", staff[isLogin].username);
            break;
        }
        else
            printf("\nLogin Unsuccessful.\nPlease Enter a Valid username and password.\n\n");
    }

    while (1)
    {
        int userChoice = menuDriven();

        if (userChoice == 1)
            checkIn();
        else if (userChoice == 2)
            checkOut();
        else if (userChoice == 3)
            displayData();
        else if (userChoice == 4)
        {
            printf("\nSuccessfully Logged Out.\n");
            break;
        }
    }

    return 0;
}

int menuDriven(void)
{
    char choice[10];

    while (1)
    {
        printf("=====Hotel Marvel=====\n\n");
        printf("Enter 1 for Check in.\n");
        printf("Enter 2 for Checkout.\n");
        printf("Enter 3 to Display all the Guest's Data.\n");
        printf("Enter 4 to Logout.\n\n");

        readLine("Enter Your Choice: ", choice, sizeof(choice));
        printf("\n");

        if (strlen(choice) == 1 && choice[0] >= '1' && choice[0] <= '4')
            return choice[0] - '0';

        printf("Enter a Valid Number.\n\n");
    }
}

int login(void)
{
    char name[20];
    char pass[20];

    printf("=====Login=====\n\n");

    readLine("Username: ", name, sizeof(name));
    readLine("Password: ", pass, sizeof(pass));

    for (int i = 0; i < STAFF_COUNT; i++)
        if ((strcmp(name, staff[i].username) == 0) && (strcmp(pass, staff[i].password) == 0))
            return i;

    return -1;
}

void checkIn(void)
{
    char NIDno[50], name[100], phoneNo[50], checkInDate[20], checkOutDate[20];

    printf("=====Check in=====\n\n");

    readNID(NIDno);

    if (isCheckedIn(NIDno))
    {
        printf("\nThis Guest is Already Checked in.\n\n");
        return;
    }

    while (1)
    {
        readLine("Enter Name: ", name, sizeof(name));

        if (strlen(name) >= 1 && strlen(name) <= NAME_MAX_LENGTH)
            break;

        printf("Name Should be 1 to %d Characters.\n\n", NAME_MAX_LENGTH);
    }

    while (1)
    {
        readLine("Enter Phone No: ", phoneNo, sizeof(phoneNo));

        if (isAllDigits(phoneNo, PHONE_LENGTH))
            break;

        printf("Phone No Should be %d Digit.\n\n", PHONE_LENGTH);
    }

    readDate("Enter Check in Date (DD-MM-YYYY): ", checkInDate);

    while (1)
    {
        readDate("Enter Checkout Date (DD-MM-YYYY): ", checkOutDate);

        if (dateToNumber(checkOutDate) >= dateToNumber(checkInDate))
            break;

        printf("Checkout Date Can NOT be Before the Check in Date.\n\n");
    }

    FILE *guestFile = fopen(GUEST_FILE, "a");

    if (guestFile == NULL)
    {
        printf("\nCould Not Open \"%s\".\n\n", GUEST_FILE);
        return;
    }

    fprintf(guestFile, "%-10s  %-20s  %-11s  %-10s  %-10s\n", NIDno, name, phoneNo, checkInDate, checkOutDate);
    fclose(guestFile);

    printf("\nCheck in Successful.\n\n");
}

void checkOut(void)
{
    char NIDno[50];

    printf("=====Checkout=====\n\n");

    readNID(NIDno);

    if (!isCheckedIn(NIDno))
    {
        printf("\nDidn't Find the NID No.\n\n");
        return;
    }

    FILE *guestFile = fopen(GUEST_FILE, "r");
    FILE *tempFile = fopen(TEMP_FILE, "w");

    if (guestFile == NULL || tempFile == NULL)
    {
        if (guestFile != NULL)
            fclose(guestFile);
        if (tempFile != NULL)
            fclose(tempFile);

        printf("\nCould Not Open \"%s\".\n\n", GUEST_FILE);
        return;
    }

    // Copy every guest except the one who is leaving.
    char line[LINE_SIZE];

    while (fgets(line, sizeof(line), guestFile) != NULL)
        if (strncmp(line, NIDno, NID_LENGTH) != 0)
            fputs(line, tempFile);

    fclose(guestFile);
    fclose(tempFile);

    remove(GUEST_FILE);
    rename(TEMP_FILE, GUEST_FILE);

    printf("\nCheckout Successful.\n\n");
}

void displayData(void)
{
    char line[LINE_SIZE];

    printf("=====All the Guest's Data=====\n\n");

    FILE *guestFile = fopen(GUEST_FILE, "r");

    if (guestFile == NULL)
    {
        printf("Could Not Open \"%s\".\n\n", GUEST_FILE);
        return;
    }

    while (fgets(line, sizeof(line), guestFile) != NULL)
        printf("%s", line);

    fclose(guestFile);

    printf("\n\n");
}

// Reads one line safely. Anything longer than the buffer is thrown away.
void readLine(const char *prompt, char *text, int size)
{
    printf("%s", prompt);
    fflush(stdout);

    if (fgets(text, size, stdin) == NULL)
    {
        printf("\n");
        exit(0);
    }

    if (strchr(text, '\n') == NULL)
    {
        int c;

        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }

    text[strcspn(text, "\r\n")] = '\0';
}

void readNID(char *NIDno)
{
    while (1)
    {
        readLine("Enter NID No: ", NIDno, 50);

        if (isAllDigits(NIDno, NID_LENGTH))
            break;

        printf("NID No Should be %d Digit.\n\n", NID_LENGTH);
    }
}

void readDate(const char *prompt, char *date)
{
    while (1)
    {
        readLine(prompt, date, 20);

        if (isValidDate(date))
            break;

        printf("Enter a Valid Date Like 24-04-2026.\n\n");
    }
}

bool isAllDigits(const char *text, size_t length)
{
    return strlen(text) == length && strspn(text, "0123456789") == length;
}

bool isValidDate(const char *date)
{
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (strlen(date) != 10 || strspn(date, "0123456789-") != 10 || date[2] != '-' || date[5] != '-')
        return false;

    int day, month, year;

    if (sscanf(date, "%2d-%2d-%4d", &day, &month, &year) != 3)
        return false;

    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0)
        daysInMonth[1] = 29;

    return year >= 1900 && month >= 1 && month <= 12 && day >= 1 && day <= daysInMonth[month - 1];
}

// Turns 24-04-2026 into 20260424, so two dates can be compared.
int dateToNumber(const char *date)
{
    int day, month, year;

    sscanf(date, "%d-%d-%d", &day, &month, &year);

    return year * 10000 + month * 100 + day;
}

bool isCheckedIn(const char *NIDno)
{
    char line[LINE_SIZE];
    bool found = false;

    FILE *guestFile = fopen(GUEST_FILE, "r");

    if (guestFile == NULL)
        return false;

    while (fgets(line, sizeof(line), guestFile) != NULL)
        if (strncmp(line, NIDno, NID_LENGTH) == 0)
        {
            found = true;
            break;
        }

    fclose(guestFile);

    return found;
}
