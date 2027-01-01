#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define FIELDS "fields.cfg"
#define RECORDS "framework.dat"
#define LINELENGTH 256
#define FIELDLENGTH 20
#define REMOVENL(buf) ((buf)[strcspn((buf), "\r\n")] = '\0')

FILE *fpFields;
FILE *fpRecords;
char fieldValue[FIELDLENGTH];
char targetRecord[FIELDLENGTH];
char fieldName[LINELENGTH];
bool status;

void clearScreen(void);
void pausePrompt(void);
void showMenu(void);
void create(void);
void display(void);
void update(char targetRecord[]);
void delete(char targetRecord[]);

int fieldCount()
{
    int fieldCount = 0;

    fpFields = fopen(FIELDS, "r");

    while (fgets(fieldName, LINELENGTH, fpFields)) {
        fieldCount++;
    }

    fclose(fpFields);

    return fieldCount;
}

void clearScreen()
{
    system("clear");
}

void pausePrompt()
{
    printf("\nPress Enter to continue...");

    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}

void showMenu()
{
    FILE *fpMenu = fopen("Menu.cfg", "r");
    fpFields = fopen(FIELDS, "r");
    int choice;

    while (fgets(fieldName, LINELENGTH, fpMenu)) {
        printf("%s", fieldName);
    }
    printf("--------------------\nEnter you choice: ");
    scanf("%d", &choice);
    printf("\n");
    
    switch (choice) {
        case 1:
            create();
            break;
        case 2:
            display();
            break;
        case 3:
            fgets(fieldName, LINELENGTH, fpFields);
            REMOVENL(fieldName);
            printf("Enter %s to update: ", fieldName);
            scanf("%s", targetRecord);
            update(targetRecord);
            break;
        case 4:
            fgets(fieldName, LINELENGTH, fpFields);
            REMOVENL(fieldName);
            printf("Enter %s to delete: ", fieldName);
            scanf("%s", targetRecord);
            delete(targetRecord);
            break;
        case 5:
            printf("Exiting the program...\n");
            exit(0);
        default:
            printf("Invalid option!\n");
            exit(1);
    }

    fclose(fpMenu);
    fclose(fpFields);
}

int main()
{
    while (true) {
        clearScreen();

        showMenu();

        pausePrompt();
    }

    return 0;
}

void create()
{
    fpFields = fopen(FIELDS, "r");
    fpRecords = fopen(RECORDS, "a");

    status = true;
    fwrite(&status, sizeof(status), 1, fpRecords);

    while (fgets(fieldName, LINELENGTH, fpFields)) {
        REMOVENL(fieldName);
        printf("Enter %s: ", fieldName);
        scanf("%[^\n]", fieldValue);

        if(fwrite(fieldValue, FIELDLENGTH, 1, fpRecords) != 1) {
            exit(1);
        }
    }

    printf("\n");
    
    fclose(fpFields);
    fclose(fpRecords);
}

void display()
{
    fpFields = fopen(FIELDS, "r");
    fpRecords = fopen(RECORDS, "rb");

    while (fread(&status, sizeof(status), 1, fpRecords)) {

        if (status == true) {

            while (fread(fieldValue, FIELDLENGTH, 1, fpRecords)) {

                fgets(fieldName, LINELENGTH, fpFields);
                REMOVENL(fieldName);

                printf("%s: %s\n", fieldName, fieldValue);

                if (feof(fpFields)) {
                    printf("--------------------\n\n");
                    rewind(fpFields);
                    break;
                }
            }
        }
        else {
            fseek(fpRecords, FIELDLENGTH * fieldCount(), SEEK_CUR);
        }
    }

    fclose(fpFields);
    fclose(fpRecords);
}

void update(char targetRecord[])
{
    fpRecords = fopen(RECORDS, "r+b");
    fpFields = fopen(FIELDS, "r");

    while (fread(&status, sizeof(status), 1, fpRecords)) {

        if (status == true) {

            fread(fieldValue, FIELDLENGTH, 1, fpRecords);

            if (!strcmp(fieldValue, targetRecord)) {

                fgets(fieldName, LINELENGTH, fpFields);
                REMOVENL(fieldName);

                printf("Enter %s to update: ", fieldName);
                scanf("%s", fieldValue);

                fseek(fpRecords, 0, SEEK_CUR);

                if (fwrite(fieldValue, FIELDLENGTH, 1, fpRecords) == 1) {
                    printf("%s updated successfully!\n", fieldName);
                    break;
                }
            }
            else {
                fseek(fpRecords, FIELDLENGTH * (fieldCount() - 1), SEEK_CUR);
            }
        }
        else {
            fseek(fpRecords, FIELDLENGTH * fieldCount(), SEEK_CUR);
        }
    }

    fclose(fpFields);
    fclose(fpRecords);
}

void delete(char targetRecord[])
{
    fpRecords = fopen(RECORDS, "r+b");

    while (fread(&status, sizeof(status), 1, fpRecords)) {

        if (status == true) {

            fread(fieldValue, FIELDLENGTH, 1, fpRecords);

            if (!strcmp(fieldValue, targetRecord)) {

                status = false;

                fseek(fpRecords, -FIELDLENGTH - sizeof(status), SEEK_CUR);

                if (fwrite(&status, sizeof(status), 1, fpRecords) == 1) {
                    printf("Record deleted successfully!\n");
                    break;
                }
            }
            else {
                fseek(fpRecords, FIELDLENGTH * (fieldCount() - 1), SEEK_CUR);
            }
        }
        else {
            fseek(fpRecords, FIELDLENGTH * fieldCount(), SEEK_CUR);
        }
    }

    fclose(fpRecords);
}