#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STUDENT_FILE "C:\\Users\\Public\\students.txt"
#define CREDENTIAL_FILE "C:\\Users\\Public\\credentials.txt"
#define TEMP_FILE "C:\\Users\\Public\\temp.txt"

struct student {
    int roll;
    char name[100];
    float marks;
};

char currentRole[32];
char currentUser[64];

void strip_newline(char *s) {
    size_t len = strlen(s);
    if (len > 0 && s[len-1] == '\n')
        s[len-1] = '\0';
}

void create_default_credentials_if_missing(void) {
    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (fp) { fclose(fp); return; }

    fp = fopen(CREDENTIAL_FILE, "w");
    if (!fp) return;

    fprintf(fp, "admin admin123 ADMIN\n");
    fprintf(fp, "staff staff123 STAFF\n");
    fprintf(fp, "guest guest123 GUEST\n");

    fclose(fp);
}

int loginSystem(void) {
    char username[64], password[64];
    char fileUser[64], filePass[64], fileRole[32];

    create_default_credentials_if_missing();

    printf("============= Login Screen =============\n");
    printf("Username: ");
    scanf("%63s", username);
    printf("Password: ");
    scanf("%63s", password);

    FILE *fp = fopen(CREDENTIAL_FILE, "r");
    if (!fp) return 0;

    while (fscanf(fp, "%63s %63s %31s", fileUser, filePass, fileRole) == 3) {
        if (strcmp(username, fileUser) == 0 && strcmp(password, filePass) == 0) {
            strcpy(currentRole, fileRole);
            strcpy(currentUser, fileUser);
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

int parse_student_line(const char *line, int *r, char *name, size_t ns, float *m) {
    char copy[256];
    strcpy(copy, line);
    strip_newline(copy);

    char *p1 = strchr(copy, '\t');
    if (!p1) return 0;
    *p1 = '\0';
    if (sscanf(copy, "%d", r) != 1) return 0;

    char *p2 = strchr(p1 + 1, '\t');
    if (!p2) return 0;
    *p2 = '\0';

    strncpy(name, p1 + 1, ns);
    sscanf(p2 + 1, "%f", m);

    return 1;
}

void addStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "a");
    if (!fp) { printf("Cannot open student file.\n"); return; }

    struct student st;

    printf("Enter Roll: ");
    scanf("%d", &st.roll);
    getchar();

    printf("Enter Name: ");
    fgets(st.name, sizeof(st.name), stdin);
    strip_newline(st.name);

    printf("Enter Marks: ");
    scanf("%f", &st.marks);

    fprintf(fp, "%d\t%s\t%.2f\n", st.roll, st.name, st.marks);
    fclose(fp);

    printf("Student Added Successfully!\n");
}

void displayStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) { printf("No records found.\n"); return; }

    char line[256];
    int roll;
    char name[100];
    float marks;

    printf("\nRoll    Name            Marks\n");
    printf("----------------------------------------\n");

    while (fgets(line, sizeof(line), fp)) {
        if (parse_student_line(line, &roll, name, sizeof(name), &marks)) {
            printf("%-7d %-15s %6.2f\n", roll, name, marks);
        }
    }

    fclose(fp);
}

void searchStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    if (!fp) { printf("No student records.\n"); return; }

    int roll;
    printf("Enter Roll to search: ");
    scanf("%d", &roll);

    char line[256];
    int r;
    char name[100];
    float marks;
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (parse_student_line(line, &r, name, sizeof(name), &marks) && r == roll) {
            printf("\nRecord Found:\n");
            printf("Roll: %d\n", r);
            printf("Name: %s\n", name);
            printf("Marks: %.2f\n", marks);
            found = 1;
            break;
        }
    }

    if (!found) printf("Record not found.\n");

    fclose(fp);
}

void updateStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen(TEMP_FILE, "w");

    if (!fp || !temp) { printf("File error.\n"); return; }

    int roll;
    printf("Enter Roll to update: ");
    scanf("%d", &roll);
    getchar();

    char line[256];
    int r;
    char name[100];
    float marks;
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (parse_student_line(line, &r, name, sizeof(name), &marks)) {
            if (r == roll) {
                char newname[100];
                float newmarks;

                printf("Enter new name: ");
                fgets(newname, sizeof(newname), stdin);
                strip_newline(newname);

                printf("Enter new marks: ");
                scanf("%f", &newmarks);

                fprintf(temp, "%d\t%s\t%.2f\n", r, newname, newmarks);
                found = 1;
            } else {
                fprintf(temp, "%d\t%s\t%.2f\n", r, name, marks);
            }
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove(STUDENT_FILE);
        rename(TEMP_FILE, STUDENT_FILE);
        printf("Record updated successfully.\n");
    } else {
        remove(TEMP_FILE);
        printf("Roll not found.\n");
    }
}

void deleteStudent(void) {
    FILE *fp = fopen(STUDENT_FILE, "r");
    FILE *temp = fopen(TEMP_FILE, "w");
    if (!fp || !temp) { printf("File error.\n"); return; }

    int roll;
    printf("Enter Roll to delete: ");
    scanf("%d", &roll);

    char line[256];
    int r;
    char name[100];
    float marks;
    int found = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (parse_student_line(line, &r, name, sizeof(name), &marks)) {
            if (r == roll) { found = 1; continue; }
            fprintf(temp, "%d\t%s\t%.2f\n", r, name, marks);
        }
    }

    fclose(fp);
    fclose(temp);

    if (found) {
        remove(STUDENT_FILE);
        rename(TEMP_FILE, STUDENT_FILE);
        printf("Record deleted successfully.\n");
    } else {
        remove(TEMP_FILE);
        printf("Roll not found.\n");
    }
}

void adminMenu() {
    int ch;
    while (1) {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Add Student\n");
        printf("2. Display Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Logout\n"); 
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: addStudent(); break;
            case 2: displayStudent(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6: return;
            default: printf("Invalid!\n");
        }
    }
}

void staffMenu() {
    int ch;
    while (1) {
        printf("\n===== STAFF MENU =====\n");
        printf("1. Display Students\n");
        printf("2. Search Student\n");
        printf("3. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: displayStudent(); break;
            case 2: searchStudent(); break;
            case 3: return;
            default: printf("Invalid!\n");
        }
    }
}

void guestMenu() {
    int ch;
    while (1) {
        printf("\n===== GUEST MENU =====\n");
        printf("1. Display Students\n");
        printf("2. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
            case 1: displayStudent(); break;
            case 2: return;
            default: printf("Invalid!\n");
        }
    }
}

void mainMenu() {
    if (strcmp(currentRole, "ADMIN") == 0)
        adminMenu();
    else if (strcmp(currentRole, "STAFF") == 0)
        staffMenu();
    else
        guestMenu();
}

int main() {
    if (loginSystem())
        mainMenu();
    else
        printf("Login Failed.\n");

    return 0;
}

