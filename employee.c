#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_EMPLOYEES 100

struct Employee {
    int id;
    char name[50];
    int dept_id;
    char address[100];
    char post[30];
    int age;
    int salary;
    char phone[11];
};

struct Employee employees[MAX_EMPLOYEES];
int employeeCount = 0;



int findIndex(int id) {
    for(int i = 0; i < employeeCount; i++) {
        if(employees[i].id == id)
            return i;
    }
    return -1;
}



void printEmployee(struct Employee *e) {
    printf("\nID          : %d\n", e->id);
    printf("Name        : %s\n", e->name);
    printf("Department  : %d\n", e->dept_id);
    printf("Address     : %s\n", e->address);
    printf("Post        : %s\n", e->post);
    printf("Age         : %d\n", e->age);
    printf("Salary      : %d\n", e->salary);
    printf("Phone       : %s\n", e->phone);
}



int employeeIdExists(int id) {
    char query[200];

    sprintf(query, "SELECT id FROM employee WHERE id = %d", id);

    if(mysql_query(conn, query)) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return -1;
    }

    MYSQL_RES *result = mysql_store_result(conn);

    if(result == NULL) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return -1;
    }

    int exists = mysql_num_rows(result) > 0;

    mysql_free_result(result);

    return exists;
}



void loadEmployees() {
    MYSQL_RES *result;
    MYSQL_ROW row;

    employeeCount = 0;

    if(mysql_query(conn, "SELECT id, name, dept_id, address, post, age, salary, phone FROM employee")) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return;
    }

    result = mysql_store_result(conn);

    if(result == NULL) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return;
    }

    while((row = mysql_fetch_row(result)) != NULL) {

        if(employeeCount == MAX_EMPLOYEES) {
            printf("Employee array is full\n");
            break;
        }

        employees[employeeCount].id = atoi(row[0]);
        snprintf(employees[employeeCount].name, sizeof(employees[employeeCount].name), "%s", row[1] ? row[1] : "");
        employees[employeeCount].dept_id = atoi(row[2]);
        snprintf(employees[employeeCount].address, sizeof(employees[employeeCount].address), "%s", row[3] ? row[3] : "");
        snprintf(employees[employeeCount].post, sizeof(employees[employeeCount].post), "%s", row[4] ? row[4] : "");
        employees[employeeCount].age = atoi(row[5]);
        employees[employeeCount].salary = atoi(row[6]);
        snprintf(employees[employeeCount].phone, sizeof(employees[employeeCount].phone), "%s", row[7] ? row[7] : "");

        employeeCount++;
    }

    mysql_free_result(result);

    printf("%d employees loaded successfully\n", employeeCount);
}



void addEmployee() {
    struct Employee e;

    char query[1000];
    char name[101];
    char address[201];
    char post[61];
    char phone[21];

    printf("\nEnter Employee ID: ");
    scanf("%d", &e.id);
    clearInput();

    int exists = employeeIdExists(e.id);

    if(exists == -1)
        return;

    if(exists == 1) {
        printf("Employee ID already exists\n");
        return;
    }

    printf("Enter Name: ");
    readLine(e.name, sizeof(e.name));

    printf("Enter Department ID: ");
    scanf("%d", &e.dept_id);
    clearInput();

    printf("Enter Address: ");
    readLine(e.address, sizeof(e.address));

    printf("Enter Post: ");
    readLine(e.post, sizeof(e.post));

    printf("Enter Age: ");
    scanf("%d", &e.age);
    clearInput();

    printf("Enter Salary: ");
    scanf("%d", &e.salary);
    clearInput();

    printf("Enter Phone: ");
    readLine(e.phone, sizeof(e.phone));


    
    mysql_real_escape_string(conn, name, e.name, strlen(e.name));
    mysql_real_escape_string(conn, address, e.address, strlen(e.address));
    mysql_real_escape_string(conn, post, e.post, strlen(e.post));
    mysql_real_escape_string(conn, phone, e.phone, strlen(e.phone));


    sprintf(query,
        "INSERT INTO employee (id, name, dept_id, address, post, age, salary, phone) "
        "VALUES (%d, '%s', %d, '%s', '%s', %d, %d, '%s')",
        e.id, name, e.dept_id, address, post, e.age, e.salary, phone
    );

    if(mysql_query(conn, query)) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return;
    }

    
    if(employeeCount < MAX_EMPLOYEES) {
        employees[employeeCount] = e;
        employeeCount++;
    }

    printf("Employee added successfully\n");
}



void printAllEmployees() {

    if(employeeCount == 0) {
        printf("\nNo employees found\n");
        return;
    }

    printf("\n%-5s %-20s %-5s %-15s %-5s %-10s %-11s %s\n",
        "ID", "NAME", "DEPT", "POST", "AGE", "SALARY", "PHONE", "ADDRESS");

    for(int i = 0; i < employeeCount; i++) {
        printf("%-5d %-20s %-5d %-15s %-5d %-10d %-11s %s\n",
            employees[i].id,
            employees[i].name,
            employees[i].dept_id,
            employees[i].post,
            employees[i].age,
            employees[i].salary,
            employees[i].phone,
            employees[i].address
        );
    }
}



void searchEmployee() {
    int id;

    printf("\nEnter Employee ID to search: ");
    scanf("%d", &id);
    clearInput();

    int pos = findIndex(id);

    if(pos == -1) {
        printf("Employee with ID %d not found\n", id);
    }
    else {
        printEmployee(&employees[pos]);
    }
}



void updateEmployee() {
    int id, pos, updateChoice;
    char query[600];
    char escaped[201];

    printf("\nEnter Employee ID to update: ");
    scanf("%d", &id);
    clearInput();

    pos = findIndex(id);

    if(pos == -1) {
        printf("Employee not found\n");
        return;
    }

    do {
        printf("\nCurrent Employee Details:");
        printEmployee(&employees[pos]);

        printf("\n====== UPDATE EMPLOYEE ======\n");
        printf("1. Name\n");
        printf("2. Department ID\n");
        printf("3. Address\n");
        printf("4. Post\n");
        printf("5. Age\n");
        printf("6. Salary\n");
        printf("7. Phone\n");
        printf("0. Done\n");

        printf("Enter your choice: ");
        scanf("%d", &updateChoice);
        clearInput();

        switch(updateChoice) {

            case 1:
                printf("Enter corrected Name: ");
                readLine(employees[pos].name, sizeof(employees[pos].name));

                mysql_real_escape_string(conn, escaped,
                    employees[pos].name, strlen(employees[pos].name));

                sprintf(query,
                    "UPDATE employee SET name='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 2:
                printf("Enter Department ID: ");
                scanf("%d", &employees[pos].dept_id);
                clearInput();

                sprintf(query,
                    "UPDATE employee SET dept_id=%d WHERE id=%d",
                    employees[pos].dept_id, id);
                break;

            case 3:
                printf("Enter Address: ");
                readLine(employees[pos].address, sizeof(employees[pos].address));

                mysql_real_escape_string(conn, escaped,
                    employees[pos].address, strlen(employees[pos].address));

                sprintf(query,
                    "UPDATE employee SET address='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 4:
                printf("Enter Post: ");
                readLine(employees[pos].post, sizeof(employees[pos].post));

                mysql_real_escape_string(conn, escaped,
                    employees[pos].post, strlen(employees[pos].post));

                sprintf(query,
                    "UPDATE employee SET post='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 5:
                printf("Enter Age: ");
                scanf("%d", &employees[pos].age);
                clearInput();

                sprintf(query,
                    "UPDATE employee SET age=%d WHERE id=%d",
                    employees[pos].age, id);
                break;

            case 6:
                printf("Enter Salary: ");
                scanf("%d", &employees[pos].salary);
                clearInput();

                sprintf(query,
                    "UPDATE employee SET salary=%d WHERE id=%d",
                    employees[pos].salary, id);
                break;

            case 7:
                printf("Enter Phone: ");
                readLine(employees[pos].phone, sizeof(employees[pos].phone));

                mysql_real_escape_string(conn, escaped,
                    employees[pos].phone, strlen(employees[pos].phone));

                sprintf(query,
                    "UPDATE employee SET phone='%s' WHERE id=%d",
                    escaped, id);
                break;

            case 0:
                printf("Update completed\n");
                break;

            default:
                printf("Invalid choice\n");
                break;
        }

        if(updateChoice >= 1 && updateChoice <= 7) {

            if(mysql_query(conn, query)) {
                printf("MySQL Error: %s\n", mysql_error(conn));

                // Reload original database values after a failed update
                loadEmployees();
            }
            else {
                printf("Employee updated successfully\n");
            }
        }

    } while(updateChoice != 0);
}



void deleteEmployee() {
    int id, pos;
    char query[200];

    printf("\nEnter Employee ID to delete: ");
    scanf("%d", &id);
    clearInput();

    pos = findIndex(id);

    if(pos == -1) {
        printf("Employee not found\n");
        return;
    }

    sprintf(query, "DELETE FROM employee WHERE id = %d", id);

    // Delete from database first
    if(mysql_query(conn, query)) {
        printf("MySQL Error: %s\n", mysql_error(conn));
        return;
    }

    // Remove from array only after successful database deletion
    for(int i = pos; i < employeeCount - 1; i++) {
        employees[i] = employees[i + 1];
    }

    employeeCount--;

    printf("Employee deleted successfully\n");
}



void employeeMenu() {
    int choice;

    do {
        printf("\n====== EMPLOYEE MANAGEMENT ======\n");
        printf("1. Add Employee\n");
        printf("2. View All Employees\n");
        printf("3. Search Employee by ID\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("0. Back\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInput();

        switch(choice) {

            case 1:
                if(employeeCount == MAX_EMPLOYEES)
                    printf("Employee list is full\n");
                else
                    addEmployee();
                break;

            case 2:
                printAllEmployees();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                updateEmployee();
                break;

            case 5:
                deleteEmployee();
                break;

            case 0:
                printf("Returning to Administration menu\n");
                break;

            default:
                printf("Invalid choice\n");
        }

    } while(choice != 0);
}
