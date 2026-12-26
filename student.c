
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Student {
    int rollNo;
    char name[50];
    float marks;
};

struct Student students[MAX];
int count = 0;

void addStudent() {
    if (count >= MAX) {
        printf("Student list is full!\n");
        return;
    }

    printf("Enter Roll Number: ");
    scanf("%d", &students[count].rollNo);

    printf("Enter Student Name: ");
    scanf(" %s", students[count].name);

    printf("Enter Marks: ");
    scanf("%f", &students[count].marks);

    count++;
    printf("Student added successfully!\n");
}

void viewStudents() {
    int i;

    if (count == 0) {
        printf("No student records found!\n");
        return;
    }

    printf("\n--- Student Details ---\n");

    for (i = 0; i < count; i++) {
        printf("\nRoll Number: %d\n", students[i].rollNo);
        printf("Name: %s\n", students[i].name);
        printf("Marks: %.2f\n", students[i].marks);
    }
}

void searchStudent() {
    int roll, i;

    printf("Enter Roll Number to Search: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            printf("\nStudent Found!\n");
            printf("Roll Number: %d\n", students[i].rollNo);
            printf("Name: %s\n", students[i].name);
            printf("Marks: %.2f\n", students[i].marks);
            return;
        }
    }

    printf("Student not found!\n");
}

void updateStudent() {
    int roll, i;

    printf("Enter Roll Number to Update: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            printf("Enter New Name: ");
            scanf(" %s", students[i].name);

            printf("Enter New Marks: ");
            scanf("%f", &students[i].marks);

            printf("Student updated successfully!\n");
            return;
        }
    }

    printf("Student not found!\n");
}

void deleteStudent() {
    int roll, i, j;

    printf("Enter Roll Number to Delete: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            for (j = i; j < count - 1; j++) {
                students[j] = students[j + 1];
            }

            count--;
            printf("Student deleted successfully!\n");
            return;
        }
    }

    printf("Student not found!\n");
}

void saveToCSV() {
    FILE *fp = fopen("students.csv", "w");
    int i;

    if (fp == NULL) {
        printf("Error creating CSV file!\n");
        return;
    }

    fprintf(fp, "Roll Number,Name,Marks\n");

    for (i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%.2f\n",
                students[i].rollNo,
                students[i].name,
                students[i].marks);
    }

    fclose(fp);
    printf("Student records saved to students.csv!\n");
}

int main() {
    int choice;

    do {
        printf("\n===== STUDENT MANAGEMENT SYSTEM =====\n");
        printf("1. Add Student\n");
        printf("2. View Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Save to CSV\n");
        printf("7. Exit\n");

        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;

            case 2:
                viewStudents();
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                updateStudent();
                break;

            case 5:
                deleteStudent();
                break;

            case 6:
                saveToCSV();
                break;

            case 7:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while (choice != 7);

    return 0;
}
