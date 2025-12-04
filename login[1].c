#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUD_FILE "students.txt"
#define CRE_FILE  "credentials.txt"
#define ATT_FILE  "attendance.txt"
#define LOG_FILE  "logs.txt"
#define REQ_FILE  "requests.txt"
#define BACK_FILE "backup.txt"

char currentUser[50];
char currentRole[20];

/* ----------------- Utility Functions ------------------ */

void logAction(const char *action) {
    FILE *fp = fopen(LOG_FILE, "a");
    if (!fp) return;
    fprintf(fp, "%s performed %s\n", currentUser, action);
    fclose(fp);
}

void ensureFileExists(const char *filename) {
    FILE *fp = fopen(filename, "a");
    if (fp) fclose(fp);
}

void pauseScreen() {
    printf("\nPress Enter to continue...");
    getchar();
    getchar();
}

/* ----------------- Login System ------------------ */

int login() {
    char u[50], p[50], r[20];
    char inUser[50], inPass[50];

    ensureFileExists(CRE_FILE);

    printf("USERNAME: ");
    scanf("%s", inUser);
    printf("PASSWORD: ");
    scanf("%s", inPass);

    FILE *fp = fopen(CRE_FILE, "r");
    if (!fp) return 0;

    while (fscanf(fp, "%s %s %s", u, p, r) == 3) {
        if (strcmp(inUser, u) == 0 && strcmp(inPass, p) == 0) {
            strcpy(currentUser, u);
            strcpy(currentRole, r);
            fclose(fp);
            logAction("logged in");
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

/* ----------------- Grade Function ------------------ */

char getGrade(float mark) {
    if (mark >= 90) return 'A';
    if (mark >= 80) return 'B';
    if (mark >= 70) return 'C';
    if (mark >= 60) return 'D';
    return 'F';
}

/* ----------------- Student Operations ------------------ */

void addStudent() {
    int roll;
    char name[50];
    float mark;

    printf("Roll: ");
    scanf("%d", &roll);

    printf("Name: ");
    scanf(" %[^\n]", name);

    printf("Mark: ");
    scanf("%f", &mark);

    FILE *fp = fopen(STUD_FILE, "a");
    fprintf(fp, "%d %s %.2f\n", roll, name, mark);
    fclose(fp);

    logAction("added a student");
    printf("Student added!\n");
}

void displayStudents() {
    FILE *fp = fopen(STUD_FILE, "r");
    if (!fp) {
        printf("No student file found!\n");
        return;
    }

    int roll;
    char name[50];
    float mark;

    printf("Roll\tName\tMark\tGrade\n");
    printf("---------------------------------\n");

    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3) {
        printf("%d\t%s\t%.2f\t%c\n", roll, name, mark, getGrade(mark));
    }

    fclose(fp);
}

void searchStudent() {
    int roll, find;
    char name[50];
    float mark;

    printf("Enter roll to search: ");
    scanf("%d", &find);

    FILE *fp = fopen(STUD_FILE, "r");

    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3) {
        if (roll == find) {
            printf("Found: %d %s %.2f Grade:%c\n", roll, name, mark, getGrade(mark));
            fclose(fp);
            return;
        }
    }

    fclose(fp);
    printf("Student not found!\n");
}

void deleteStudent() {
    int delRoll;
    printf("Enter roll to delete: ");
    scanf("%d", &delRoll);

    FILE *fp = fopen(STUD_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    int roll;
    char name[50];
    float mark;
    int found = 0;

    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3) {
        if (roll != delRoll) {
            fprintf(temp, "%d %s %.2f\n", roll, name, mark);
        } else found = 1;
    }

    fclose(fp);
    fclose(temp);

    remove(STUD_FILE);
    rename("temp.txt", STUD_FILE);

    if (found) printf("Student deleted!\n");
    else printf("Roll not found!\n");
}

void updateStudent() {
    int updateRoll;
    printf("Enter roll to update: ");
    scanf("%d", &updateRoll);

    FILE *fp = fopen(STUD_FILE, "r");
    FILE *temp = fopen("temp.txt", "w");

    int roll;
    char name[50];
    float mark;
    int found = 0;

    while (fscanf(fp, "%d %s %f", &roll, name, &mark) == 3) {
        if (roll == updateRoll) {
            found = 1;
            char newName[50];
            float newMark;

            printf("New Name: ");
            scanf(" %[^\n]", newName);
            printf("New Mark: ");
            scanf("%f", &newMark);

            fprintf(temp, "%d %s %.2f\n", roll, newName, newMark);
        } else {
            fprintf(temp, "%d %s %.2f\n", roll, name, mark);
        }
    }

    fclose(fp);
    fclose(temp);

    remove(STUD_FILE);
    rename("temp.txt", STUD_FILE);

    if (found) printf("Student updated!\n");
    else printf("Roll not found!\n");
}

/* ---------------- Sorting Function ---------------- */

void sortStudentsByMarks() {
    FILE *fp = fopen(STUD_FILE, "r");
    if (!fp) {
        printf("No student file!\n");
        return;
    }

    struct S { int r; char n[50]; float m; } arr[500];

    int count = 0;

    while (fscanf(fp, "%d %s %f", &arr[count].r, arr[count].n, &arr[count].m) == 3)
        count++;

    fclose(fp);

    // Bubble Sort (Descending order of marks)
    for (int i = 0; i < count - 1; i++)
        for (int j = i + 1; j < count; j++)
            if (arr[j].m > arr[i].m) {
                struct S temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }

    printf("\nSorted by Highest Marks:\n");
    printf("Roll\tName\tMark\n");

    for (int i = 0; i < count; i++)
        printf("%d\t%s\t%.2f\n", arr[i].r, arr[i].n, arr[i].m);
}

/* ----------------- MAIN MENU ------------------ */

void menu() {
    int choice;

    while (1) {
        printf("\n--- STUDENT MANAGEMENT SYSTEM ---\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Update Student\n");
        printf("6. Sort by Marks\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: updateStudent(); break;
            case 6: sortStudentsByMarks(); break;
            case 7: exit(0);
            default: printf("Invalid!\n");
        }
    }
}

/* ----------------- MAIN FUNCTION ------------------ */

int main() {
    if (login()) {
        printf("\nLogin Successful!\n");
        menu();
    } else {
        printf("\nInvalid Login. Exiting...\n");
    }
    return 0;
}
