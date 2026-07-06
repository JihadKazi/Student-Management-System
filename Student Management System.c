#include <stdio.h>
#include <string.h>

struct Student {
    int roll;
    char name[50];
    char dept[50];
    float cgpa;
};

struct Student s[100];
int count = 0;
FILE *fp;

void loadData() {
    fp = fopen("students.txt", "r");
    if (fp == NULL) return;

    while (fscanf(fp, "%d %s %s %f",
                  &s[count].roll,
                  s[count].name,
                  s[count].dept,
                  &s[count].cgpa) != EOF) {
        count++;
    }
    fclose(fp);
}


void saveData() {
    fp = fopen("students.txt", "w");
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %s %.2f\n",
                s[i].roll, s[i].name, s[i].dept, s[i].cgpa);
    }
    fclose(fp);
}

void addStudent() {
    printf("Enter Roll: ");
    scanf("%d", &s[count].roll);

    printf("Enter Name: ");
    scanf("%s", s[count].name);

    printf("Enter Department: ");
    scanf("%s", s[count].dept);

    printf("Enter CGPA: ");
    scanf("%f", &s[count].cgpa);

    count++;
    saveData();
    printf("Student Added!\n");
}

void viewStudents() {
    if (count == 0) {
        printf("No records found.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d %s %s %.2f\n",
               s[i].roll, s[i].name, s[i].dept, s[i].cgpa);
    }
}

void searchByRoll() {
    int r;
    printf("Enter Roll: ");
    scanf("%d", &r);

    for (int i = 0; i < count; i++) {
        if (s[i].roll == r) {
            printf("%d %s %s %.2f\n",
                   s[i].roll, s[i].name, s[i].dept, s[i].cgpa);
            return;
        }
    }
    printf("Not found.\n");
}

void searchByName() {
    char n[50];
    printf("Enter Name: ");
    scanf("%s", n);

    for (int i = 0; i < count; i++) {
        if (strcmp(s[i].name, n) == 0) {
            printf("%d %s %s %.2f\n",
                   s[i].roll, s[i].name, s[i].dept, s[i].cgpa);
            return;
        }
    }
    printf("Not found.\n");
}

void searchByDept() {
    char d[50];
    printf("Enter Department: ");
    scanf("%s", d);

    for (int i = 0; i < count; i++) {
        if (strcmp(s[i].dept, d) == 0) {
            printf("%d %s %s %.2f\n",
                   s[i].roll, s[i].name, s[i].dept, s[i].cgpa);
        }
    }
}

void updateStudent() {
    int r;
    printf("Enter Roll to Update: ");
    scanf("%d", &r);

    for (int i = 0; i < count; i++) {
        if (s[i].roll == r) {
            printf("Enter New Name: ");
            scanf("%s", s[i].name);

            printf("Enter New Department: ");
            scanf("%s", s[i].dept);

            printf("Enter New CGPA: ");
            scanf("%f", &s[i].cgpa);

            saveData();
            printf("Updated!\n");
            return;
        }
    }
    printf("Not found.\n");
}

void deleteStudent() {
    int r;
    printf("Enter Roll to Delete: ");
    scanf("%d", &r);

    for (int i = 0; i < count; i++) {
        if (s[i].roll == r) {
            for (int j = i; j < count - 1; j++) {
                s[j] = s[j + 1];
            }
            count--;
            saveData();
            printf("Deleted!\n");
            return;
        }
    }
    printf("Not found.\n");
}

void sortRollAsc() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (s[i].roll > s[j].roll) {
                struct Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    viewStudents();
}

void sortRollDesc() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (s[i].roll < s[j].roll) {
                struct Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    viewStudents();
}

void sortCGPAAsc() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (s[i].cgpa > s[j].cgpa) {
                struct Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    viewStudents();
}

void sortCGPADesc() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (s[i].cgpa < s[j].cgpa) {
                struct Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    viewStudents();
}

void sortNameAsc() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(s[i].name, s[j].name) > 0) {
                struct Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    viewStudents();
}

void sortNameDesc() {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(s[i].name, s[j].name) < 0) {
                struct Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }
    }
    viewStudents();
}

int main() {
    loadData();

    int choice;

    while (1) {
        printf("\n1.Add Student\n2.View\n3.Search Roll\n4.Search Name\n5.Search Dept\n");
        printf("6.Update\n7.Delete\n8.Sort Roll Asc\n9.Sort Roll Desc\n");
        printf("10.Sort CGPA Asc\n11.Sort CGPA Desc\n12.Sort Name A-Z\n13.Sort Name Z-A\n14.Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: viewStudents(); break;
            case 3: searchByRoll(); break;
            case 4: searchByName(); break;
            case 5: searchByDept(); break;
            case 6: updateStudent(); break;
            case 7: deleteStudent(); break;
            case 8: sortRollAsc(); break;
            case 9: sortRollDesc(); break;
            case 10: sortCGPAAsc(); break;
            case 11: sortCGPADesc(); break;
            case 12: sortNameAsc(); break;
            case 13: sortNameDesc(); break;
            case 14: return 0;
            default: printf("Invalid!\n");
        }
    }

    return 0;
}
