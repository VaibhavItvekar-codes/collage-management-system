#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <mysql.h>

#define MAX_STUDENTS 100

struct Student {
    int id;
    char name[50];
    int course_id;
    char address[100];
    char program[30];
    int age;
    int semester;
    char phone[15];
};

struct Student students[MAX_STUDENTS];
int studentCount = 0;

MYSQL *conn = NULL;

void clearInput()
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void readLine(char str[], int size)
{
    fgets(str, size, stdin);

    str[strcspn(str, "\n")] = '\0';
}

int findStudentIndex(int id) {
    for (int i = 0; i < studentCount; i++) {
        if (students[i].id == id)
            return i;
    }
    return -1;
}

void printStudent(struct Student *s) {
    printf("\nID          : %d\n", s->id);
    printf("Name        : %s\n", s->name);
    printf("Course ID   : %d\n", s->course_id);
    printf("Address     : %s\n", s->address);
    printf("Program     : %s\n", s->program);
    printf("Age         : %d\n", s->age);
    printf("Semester    : %d\n", s->semester);
    printf("Phone       : %s\n", s->phone);
}

int studentIdExists(int id) {
    char query[200];

    sprintf(query, "SELECT id FROM student WHERE id = %d", id);

    if (mysql_query(conn, query)) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return -1;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if (result == NULL) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return -1;
    }

    int exists = mysql_num_rows(result) > 0;

    mysql_free_result(result);

    return exists;
}

void loadStudents() {
    MYSQL_RES *result;
    MYSQL_ROW row;

    studentCount = 0;

    if (mysql_query(conn, "SELECT id, name, course_id, address, program, age, semester, phone FROM student")) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if (result == NULL) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return;
    }

    while ((row = mysql_fetch_row(result)) != NULL) {
        if (studentCount == MAX_STUDENTS) {
            printf("Student array is full\n");
            break;
        }

        students[studentCount].id = atoi(row[0]);
        snprintf(students[studentCount].name, sizeof(students[studentCount].name), "%s", row[1] ? row[1] : "");
        students[studentCount].course_id = atoi(row[2]);
        snprintf(students[studentCount].address, sizeof(students[studentCount].address), "%s", row[3] ? row[3] : "");
        snprintf(students[studentCount].program, sizeof(students[studentCount].program), "%s", row[4] ? row[4] : "");
        students[studentCount].age = atoi(row[5]);
        students[studentCount].semester = atoi(row[6]);
        snprintf(students[studentCount].phone, sizeof(students[studentCount].phone), "%s", row[7] ? row[7] : "");

        studentCount++;
    }

    mysql_free_result(result);

    printf("%d students loaded successfully\n", studentCount);
}

void addStudent() {
    struct Student s;

    char query[1000];
    char name[101];
    char address[201];
    char program[61];
    char phone[21];

    printf("\nEnter Student ID: ");
    scanf("%d", &s.id);
    clearInput();

    int exists = studentIdExists(s.id);

    if (exists == -1)
        return;

    if (exists == 1) {
        printf("Student ID already exists\n");
        return;
    }

    printf("Enter Name: ");
    readLine(s.name, sizeof(s.name));

    printf("Enter Course ID: ");
    scanf("%d", &s.course_id);
    clearInput();

    printf("Enter Address: ");
    readLine(s.address, sizeof(s.address));

    printf("Enter Program: ");
    readLine(s.program, sizeof(s.program));

    printf("Enter Age: ");
    scanf("%d", &s.age);
    clearInput();

    printf("Enter Semester: ");
    scanf("%d", &s.semester);
    clearInput();

    printf("Enter Phone: ");
    readLine(s.phone, sizeof(s.phone));

    mysql_real_escape_string(conn, name, s.name, strlen(s.name));
    mysql_real_escape_string(conn, address, s.address, strlen(s.address));
    mysql_real_escape_string(conn, program, s.program, strlen(s.program));
    mysql_real_escape_string(conn, phone, s.phone, strlen(s.phone));

    sprintf(query,
        "INSERT INTO student (id, name, course_id, address, program, age, semester, phone) "
        "VALUES (%d, '%s', %d, '%s', '%s', %d, %d, '%s')",
        s.id, name, s.course_id, address, program, s.age, s.semester, phone
    );

    if (mysql_query(conn, query)) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return;
    }

    if (studentCount < MAX_STUDENTS) {
        students[studentCount] = s;
        studentCount++;
    }

    printf("Student added successfully\n");
}

void printAllStudents() {
    if (studentCount == 0) {
        printf("\nNo students found\n");
        return;
    }

    printf("\n%-5s %-20s %-7s %-15s %-5s %-8s %-11s %s\n",
        "ID", "NAME", "COURSE", "PROGRAM", "AGE", "SEMESTER", "PHONE", "ADDRESS");

    for (int i = 0; i < studentCount; i++) {
        printf("%-5d %-20s %-7d %-15s %-5d %-8d %-11s %s\n",
            students[i].id,
            students[i].name,
            students[i].course_id,
            students[i].program,
            students[i].age,
            students[i].semester,
            students[i].phone,
            students[i].address
        );
    }
}

void searchStudent() {
    int id;

    printf("\nEnter Student ID to search: ");
    scanf("%d", &id);
    clearInput();

    int pos = findStudentIndex(id);

    if (pos == -1) {
        printf("Student with ID %d not found\n", id);
    }
    else {
        printStudent(&students[pos]);
    }
}

void updateStudent() {
    int id, pos, updateChoice;
    char query[600];
    char escaped[201];

    printf("\nEnter Student ID to update: ");
    scanf("%d", &id);
    clearInput();

    pos = findStudentIndex(id);

    if (pos == -1) {
        printf("Student not found\n");
        return;
    }

    do {
        printf("\nCurrent Student Details:");
        printStudent(&students[pos]);

        printf("\n====== UPDATE STUDENT ======\n");
        printf("1. Name\n");
        printf("2. Course ID\n");
        printf("3. Address\n");
        printf("4. Program\n");
        printf("5. Age\n");
        printf("6. Semester\n");
        printf("7. Phone\n");
        printf("0. Done\n");

        printf("Enter your choice: ");
        scanf("%d", &updateChoice);
        clearInput();

        switch (updateChoice) {
            case 1:
                printf("Enter corrected Name: ");
                readLine(students[pos].name, sizeof(students[pos].name));

                mysql_real_escape_string(conn, escaped,
                    students[pos].name, strlen(students[pos].name));

                sprintf(query,
                    "UPDATE student SET name='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 2:
                printf("Enter Course ID: ");
                scanf("%d", &students[pos].course_id);
                clearInput();

                sprintf(query,
                    "UPDATE student SET course_id=%d WHERE id=%d",
                    students[pos].course_id, id);
                break;

            case 3:
                printf("Enter Address: ");
                readLine(students[pos].address, sizeof(students[pos].address));

                mysql_real_escape_string(conn, escaped,
                    students[pos].address, strlen(students[pos].address));

                sprintf(query,
                    "UPDATE student SET address='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 4:
                printf("Enter Program: ");
                readLine(students[pos].program, sizeof(students[pos].program));

                mysql_real_escape_string(conn, escaped,
                    students[pos].program, strlen(students[pos].program));

                sprintf(query,
                    "UPDATE student SET program='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 5:
                printf("Enter Age: ");
                scanf("%d", &students[pos].age);
                clearInput();

                sprintf(query,
                    "UPDATE student SET age=%d WHERE id=%d",
                    students[pos].age, id);
                break;

            case 6:
                printf("Enter Semester: ");
                scanf("%d", &students[pos].semester);
                clearInput();

                sprintf(query,
                    "UPDATE student SET semester=%d WHERE id=%d",
                    students[pos].semester, id);
                break;

            case 7:
                printf("Enter Phone: ");
                readLine(students[pos].phone, sizeof(students[pos].phone));

                mysql_real_escape_string(conn, escaped,
                    students[pos].phone, strlen(students[pos].phone));

                sprintf(query,
                    "UPDATE student SET phone='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 0:
                printf("Update completed\n");
                break;

            default:
                printf("Invalid choice\n");
                break;
        }

        if (updateChoice >= 1 && updateChoice <= 7) {
            if (mysql_query(conn, query)) {
                printf("MySQL Error: %s\n", mysql_error(conn));

                // Reload original database values after a failed update
                loadStudents();
            }
            else {
                printf("Student updated successfully\n");
            }
        }

    } while (updateChoice != 0);
}

void deleteStudent() {
    int id, pos;
    char query[200];

    printf("\nEnter Student ID to delete: ");
    scanf("%d", &id);
    clearInput();

    pos = findStudentIndex(id);

    if (pos == -1) {
        printf("Student not found\n");
        return;
    }

    sprintf(query, "DELETE FROM student WHERE id = %d", id);

    // Delete from database first
    if (mysql_query(conn, query)) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return;
    }

    // Remove from array only after successful database deletion
    for (int i = pos; i < studentCount - 1; i++) {
        students[i] = students[i + 1];
    }

    studentCount--;

    printf("Student deleted successfully\n");
}

void studentMenu() {
    int choice;

    do {
        printf("\n====== STUDENT MANAGEMENT ======\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student by ID\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("0. Back\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1:
                if (studentCount == MAX_STUDENTS)
                    printf("Student list is full\n");
                else
                    addStudent();
                break;

            case 2:
                printAllStudents();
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

            case 0:
                printf("Returning to Administration menu\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice != 0);
}
