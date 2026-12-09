#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <mysql.h>

#define MAX_STUDENTS 100

struct Student {
    int id;
    char name[50];
    int course_id;
    int year;
    char phone[15];
};

struct Student students[MAX_STUDENTS];
int studentCount = 0;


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
    printf("year         : %d\n", s->year);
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

    if (mysql_query(conn, "SELECT id, name, course_id,year, phone FROM student")) {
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
        students[studentCount].year = atoi(row[3]);
        snprintf(students[studentCount].phone, sizeof(students[studentCount].phone), "%s", row[4] ? row[4] : "");

        studentCount++;
    }

    mysql_free_result(result);

    printf("%d students loaded successfully\n", studentCount);
}

void addStudent() {
    struct Student s;

    char query[1000];
    char name[101];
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

    int cr = courseIdExists(s.course_id);
      if (cr == -1) return;
      if (cr == 0) { printf("Course with ID %d not found\n", s.course_id); return; }

    printf("Enter year: ");
    scanf("%d", &s.year);
    clearInput();


    printf("Enter Phone: ");
    readLine(s.phone, sizeof(s.phone));

    mysql_real_escape_string(conn, name, s.name, strlen(s.name));
    mysql_real_escape_string(conn, phone, s.phone, strlen(s.phone));

    sprintf(query,
        "INSERT INTO student (id, name, course_id, year, phone) "
        "VALUES (%d, '%s', %d, %d, '%s')",
        s.id, name, s.course_id, s.year, phone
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

    printf("\n%-5s %-20s %-7s %-5s %-11s \n",
        "ID", "NAME", "COURSE","year","PHONE");

    for (int i = 0; i < studentCount; i++) {
        printf("%-5d %-20s %-7d %-5d %-11s \n",
            students[i].id,
            students[i].name,
            students[i].course_id,
            students[i].year,
            students[i].phone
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
        printf("3. year\n");
        printf("4. phone\n");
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
                printf("Enter year: ");
                scanf("%d", &students[pos].year);
                clearInput();

                sprintf(query,
                    "UPDATE student SET year=%d WHERE id=%d",
                    students[pos].year, id);
                break;


            case 4:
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

        if (updateChoice >= 1 && updateChoice <= 4) {
            if (mysql_query(conn, query)) {
                printf("MySQL Error: %s\n", mysql_error(conn));

            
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

   
    if (mysql_query(conn, query)) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return;
    }

    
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
