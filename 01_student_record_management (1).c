/*
 * Project 1: Student Record Management
 * Concepts: Structures, Arrays, Functions
 * Features: Add, search, update, delete, and display student records.
 *
 * Compile: gcc 01_student_record_management.c -o student_records
 * Run:     ./student_records
 */

#include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100
#define NAME_SIZE 50
#define COURSE_SIZE 50

typedef struct {
    int roll_no;
    char name[NAME_SIZE];
    char course[COURSE_SIZE];
    int age;
    float marks;
} Student;

Student students[MAX_STUDENTS];
int student_count = 0;

void clear_input(void);
int read_int(const char *prompt);
float read_float(const char *prompt);
void read_string(const char *prompt, char *destination, int size);
int find_student(int roll_no);
void add_student(void);
void search_student(void);
void update_student(void);
void delete_student(void);
void display_students(void);

int main(void) {
    int choice;

    do {
        printf("\n========== STUDENT RECORD MANAGEMENT ==========\n");
        printf("1. Add student\n");
        printf("2. Search student\n");
        printf("3. Update student\n");
        printf("4. Delete student\n");
        printf("5. Display all students\n");
        printf("0. Exit\n");

        choice = read_int("Enter your choice: ");

        switch (choice) {
            case 1: add_student(); break;
            case 2: search_student(); break;
            case 3: update_student(); break;
            case 4: delete_student(); break;
            case 5: display_students(); break;
            case 0: printf("Program closed.\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void clear_input(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard remaining input. */
    }
}

int read_int(const char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1) {
            clear_input();
            return value;
        }
        printf("Please enter a valid whole number.\n");
        clear_input();
    }
}

float read_float(const char *prompt) {
    float value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%f", &value) == 1) {
            clear_input();
            return value;
        }
        printf("Please enter a valid number.\n");
        clear_input();
    }
}

void read_string(const char *prompt, char *destination, int size) {
    printf("%s", prompt);
    if (fgets(destination, size, stdin) != NULL) {
        destination[strcspn(destination, "\n")] = '\0';
    } else {
        destination[0] = '\0';
    }
}

int find_student(int roll_no) {
    int i;
    for (i = 0; i < student_count; i++) {
        if (students[i].roll_no == roll_no) {
            return i;
        }
    }
    return -1;
}

void add_student(void) {
    Student student;

    if (student_count >= MAX_STUDENTS) {
        printf("The record limit (%d) has been reached.\n", MAX_STUDENTS);
        return;
    }

    printf("\n--- Add Student ---\n");
    student.roll_no = read_int("Roll number: ");

    if (find_student(student.roll_no) != -1) {
        printf("That roll number already exists.\n");
        return;
    }

    read_string("Name: ", student.name, NAME_SIZE);
    student.age = read_int("Age: ");
    read_string("Course: ", student.course, COURSE_SIZE);
    student.marks = read_float("Marks: ");

    students[student_count++] = student;
    printf("Student added successfully.\n");
}

void print_student(const Student *student) {
    printf("\nRoll number: %d\nName: %s\nAge: %d\nCourse: %s\nMarks: %.2f\n",
           student->roll_no, student->name, student->age,
           student->course, student->marks);
}

void search_student(void) {
    int roll_no = read_int("Enter roll number to search: ");
    int index = find_student(roll_no);

    if (index == -1) {
        printf("Student not found.\n");
    } else {
        print_student(&students[index]);
    }
}

void update_student(void) {
    int roll_no = read_int("Enter roll number to update: ");
    int index = find_student(roll_no);

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    printf("Enter the new details below.\n");
    read_string("New name: ", students[index].name, NAME_SIZE);
    students[index].age = read_int("New age: ");
    read_string("New course: ", students[index].course, COURSE_SIZE);
    students[index].marks = read_float("New marks: ");
    printf("Student updated successfully.\n");
}

void delete_student(void) {
    int roll_no = read_int("Enter roll number to delete: ");
    int index = find_student(roll_no);
    int i;

    if (index == -1) {
        printf("Student not found.\n");
        return;
    }

    for (i = index; i < student_count - 1; i++) {
        students[i] = students[i + 1];
    }
    student_count--;
    printf("Student deleted successfully.\n");
}

void display_students(void) {
    int i;

    if (student_count == 0) {
        printf("No student records to display.\n");
        return;
    }

    printf("\n%-10s %-20s %-8s %-20s %-10s\n",
           "Roll No.", "Name", "Age", "Course", "Marks");
    printf("---------------------------------------------------------------------\n");

    for (i = 0; i < student_count; i++) {
        printf("%-10d %-20s %-8d %-20s %-10.2f\n",
               students[i].roll_no, students[i].name,
               students[i].age, students[i].course, students[i].marks);
    }
}
