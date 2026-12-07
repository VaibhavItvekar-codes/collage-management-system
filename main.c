#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mysql.h>

MYSQL *conn;   // one connection, used by every service

void connectDB() {
    conn = mysql_init(NULL);

    if (conn == NULL) {
        printf("MySQL initialization failed\n");
        exit(1);
    }

    if (mysql_real_connect(conn, "127.0.0.1", "collegeuser", "college123",
                           "college", 3306, NULL, 0) == NULL) {
        printf("Database connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        exit(1);
    }

    printf("Connected to college database\n");
}

void clearInput() {
    int c = getchar();
    while (c != '\n' && c != EOF)
        c = getchar();
}

void readLine(char str[], int size) {
    int i = 0;
    if (fgets(str, size, stdin) == NULL) {
        str[0] = '\0';
        return;
    }
    while (str[i] != '\0' && str[i] != '\n')
        i++;
    if (str[i] == '\n')
        str[i] = '\0';
    else
        clearInput();
}

// Order matters: course.c uses employee functions,
// student.c uses course functions.
#include "employee.c"
#include "course.c"
#include "student.c"

int main() {
    int choice;

    connectDB();
    loadEmployees();
    loadCourses();
    loadStudents();

    do {
        printf("\n===== ADMINISTRATION =====\n");
        printf("1. Employee services\n");
        printf("2. Course services\n");
        printf("3. Student services\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch (choice) {
            case 1: employeeMenu(); break;
            case 2: courseMenu();   break;
            case 3: studentMenu();  break;
            case 0:
                mysql_close(conn);
                printf("Bye\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 0);

    return 0;
}

    
