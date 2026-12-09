#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <mysql.h>


#define MAX_COURSES 100

struct Course {
    int id;
    char name[50];
    int duration;
    int fees;
    int teacher_id;
};




struct Course courses[MAX_COURSES];
int courseCount = 0;

int findcourseindex(int id) {
    for(int i = 0; i < courseCount; i++)
        if(courses[i].id == id)
            return i;
    return -1;
}

void printCourse(struct Course *c) {
    printf("\nCourse ID   : %d\n", c->id);
    printf("Course Name : %s\n", c->name);
    printf("Duration    : %d\n", c->duration);
    printf("Fees        : %d\n", c->fees);
    printf("Teacher  : %d\n", c->teacher_id);
}

int courseIdExists(int id) {
    char query[200];
    MYSQL_RES *result;

    sprintf(query, "SELECT id FROM course WHERE id=%d", id);

    if(mysql_query(conn, query)) {
        printf("%s\n", mysql_error(conn));
        return -1;
    }

    result = mysql_store_result(conn);
    if(result == NULL)
        return -1;

    int exists = mysql_num_rows(result) > 0;
    mysql_free_result(result);

    return exists;
}

void loadCourses() {
    MYSQL_RES *result;
    MYSQL_ROW row;

    courseCount = 0;

    if(mysql_query(conn,
       "SELECT id,name,duration,fees,teacher_id FROM course")) {
        printf("%s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);
    if(result == NULL)
        return;

    while((row = mysql_fetch_row(result)) != NULL) {
        if(courseCount == MAX_COURSES)
            break;

        courses[courseCount].id = atoi(row[0]);
        strcpy(courses[courseCount].name, row[1] ? row[1] : "");
        courses[courseCount].duration = atoi(row[2]);
        courses[courseCount].fees = atoi(row[3]);
        courses[courseCount].teacher_id = atoi(row[4]);

        courseCount++;
    }

    mysql_free_result(result);
    printf("%d courses loaded successfully\n", courseCount);
}

void addCourse() {
    struct Course c;
    char query[500], name[101];

    printf("\nEnter Course ID: ");
    scanf("%d", &c.id);
    clearInput();

    int exists = courseIdExists(c.id);

    if(exists == -1) return;

    if(exists) {
        printf("Course ID already exists\n");
        return;
    }

    printf("Enter Course Name: ");
    readLine(c.name, sizeof(c.name));

    printf("Enter Duration: ");
    scanf("%d", &c.duration);
    clearInput();

    printf("Enter Fees: ");
    scanf("%d", &c.fees);
    clearInput();

    printf("Enter Teacher ID: ");
    scanf("%d", &c.teacher_id);
    clearInput();

    int t = employeeIdExists(c.teacher_id);
         if (t == -1) return;
         if (t == 0) { printf("Teacher with ID %d not found\n", c.teacher_id); return; }

    mysql_real_escape_string(conn, name, c.name, strlen(c.name));

    sprintf(query,
        "INSERT INTO course(id,name,duration,fees,teacher_id) "
        "VALUES(%d,'%s',%d,%d,%d)",
        c.id, name, c.duration, c.fees, c.teacher_id);

    if(mysql_query(conn, query)) {
        printf("%s\n", mysql_error(conn));
        return;
    }

    if(courseCount < MAX_COURSES)
        courses[courseCount++] = c;

    printf("Course added successfully\n");
}

void printAllCourses() {
    if(courseCount == 0) {
        printf("No courses found\n");
        return;
    }

    printf("\n%-5s %-20s %-10s %-10s %-10s\n",
           "ID", "NAME", "DURATION", "FEES", "TEACHER");

    for(int i = 0; i < courseCount; i++) {
        printf("%-5d %-20s %-10d %-10d %-10d\n",
            courses[i].id,
            courses[i].name,
            courses[i].duration,
            courses[i].fees,
            courses[i].teacher_id);
    }
}

void searchCourse() {
    int id, pos;

    printf("\nEnter Course ID: ");
    scanf("%d", &id);
    clearInput();

    pos = findcourseindex(id);

    if(pos == -1)
        printf("Course not found\n");
    else
        printCourse(&courses[pos]);
}

void updateCourse() {
    int id, pos, ch;
    char query[500], escaped[101];

    printf("\nEnter Course ID to update: ");
    scanf("%d", &id);
    clearInput();

    pos = findcourseindex(id);

    if(pos == -1) {
        printf("Course not found\n");
        return;
    }

    do {
        printCourse(&courses[pos]);

        printf("\n1. Course Name\n");
        printf("2. Duration\n");
        printf("3. Fees\n");
        printf("4. Teacher ID\n");
        printf("0. Done\n");

        printf("Enter choice: ");
        scanf("%d", &ch);
        clearInput();

        switch(ch) {
            case 1:
                printf("Enter Course Name: ");
                readLine(courses[pos].name, sizeof(courses[pos].name));

                mysql_real_escape_string(conn, escaped,
                    courses[pos].name, strlen(courses[pos].name));

                sprintf(query,
                    "UPDATE course SET name='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 2:
                printf("Enter Duration: ");
                scanf("%d", &courses[pos].duration);
                clearInput();

                sprintf(query,
                    "UPDATE course SET duration=%d WHERE id=%d",
                    courses[pos].duration, id);
                break;

            case 3:
                printf("Enter Fees: ");
                scanf("%d", &courses[pos].fees);
                clearInput();

                sprintf(query,
                    "UPDATE course SET fees=%d WHERE id=%d",
                    courses[pos].fees, id);
                break;

            case 4:
                printf("Enter Teacher ID: ");
                scanf("%d", &courses[pos].teacher_id);
                clearInput();

                sprintf(query,
                    "UPDATE course SET teacher_id=%d WHERE id=%d",
                    courses[pos].teacher_id, id);
                break;

            case 0:
                printf("Update completed\n");
                break;

            default:
                printf("Invalid choice\n");
                break;
        }

        if(ch >= 1 && ch <= 4) {
            if(mysql_query(conn, query)) {
                printf("%s\n", mysql_error(conn));
                loadCourses();
                pos = findcourseindex(id);
                if(pos == -1) return;
            }
            else
                printf("Course updated successfully\n");
        }

    } while(ch != 0);
}

void deleteCourse() {
    int id, pos;
    char query[200];

    printf("\nEnter Course ID to delete: ");
    scanf("%d", &id);
    clearInput();

    pos = findcourseindex(id);

    if(pos == -1) {
        printf("Course not found\n");
        return;
    }

    sprintf(query, "DELETE FROM course WHERE id=%d", id);

    if(mysql_query(conn, query)) {
        printf("%s\n", mysql_error(conn));
        return;
    }

    for(int i = pos; i < courseCount - 1; i++)
        courses[i] = courses[i + 1];

    courseCount--;

    printf("Course deleted successfully\n");
}

void courseMenu() {
    int choice;

    do {
        printf("\n====== COURSE MANAGEMENT ======\n");
        printf("1. Add Course\n");
        printf("2. View All Courses\n");
        printf("3. Search Course\n");
        printf("4. Update Course\n");
        printf("5. Delete Course\n");
        printf("0. Back\n");

        printf("Enter choice: ");
        scanf("%d", &choice);
        clearInput();

        switch(choice) {
            case 1:
                if(courseCount == MAX_COURSES)
                    printf("Course list is full\n");
                else
                    addCourse();
                break;

            case 2: printAllCourses(); break;
            case 3: searchCourse(); break;
            case 4: updateCourse(); break;
            case 5: deleteCourse(); break;
            case 0: printf("Returning to menu\n"); break;
            default: printf("Invalid choice\n");
        }

    } while(choice != 0);
}
