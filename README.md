
# College Management System

A console application written in C with a MySQL database. It lets you manage
employees, courses and students: add, view, search, update and delete records.
All data is stored in MySQL, so it is still there after you close the program.

## Features

- **Employees:** add, view all, search by ID, update, delete
- **Courses:** the same operations, and each course has a teacher
- **Students:** the same operations, and each student belongs to a course
- **Linked data:** a course needs an existing teacher, and a student needs an
  existing course. A teacher who still has courses cannot be deleted.

## Project files

| File | What it does |
|---|---|
| `main.c` | Connects to the database and shows the main menu |
| `employee.c` | Employee service |
| `course.c` | Course service |
| `student.c` | Student service |
| `database.sql` | Creates the database, tables, login and sample data |

Only `main.c` is compiled. It includes the other three files.

## What you need

- MySQL Server
- The MySQL C library (included with MySQL Server on Windows)
- GCC

## How to run

**1. Set up the database.** In the project folder, run:

```
mysql -u root -p < database.sql
```

This creates the `college` database, the tables, the `collegeuser` login
(password `college123`) and sample data: 5 employees, 4 courses and 10 students.

**2. Compile.** Windows example (change the paths to match your MySQL install):

```
gcc main.c -o college.exe -I"C:\Program Files\MySQL\MySQL Server 8.4\include" -L"C:\Program Files\MySQL\MySQL Server 8.4\lib" -lmysql
```

**3. Run:**

```
college.exe
```

If Windows reports that `libmysql.dll` is missing, copy it from the `lib`
folder of your MySQL installation into the project folder.

## Troubleshooting

| Problem | Fix |
|---|---|
| `Access denied for user 'collegeuser'` | Run `database.sql` first. It creates this user. |
| `0 employees loaded` | The tables are empty. Run `database.sql` again. |
| `mysql.h: No such file or directory` | The `-I` path in the compile command is wrong for your computer. |

Running `database.sql` again resets all tables to the sample data.

## Database tables

- `employee(id, name, dept_id, address, post, age, salary, phone)`
- `course(id, name, duration, fees, teacher_id)`: `teacher_id` points to `employee(id)`
- `student(id, name, phone, year, course_id)`: `course_id` points to `course(id)`

## How it works

When the program starts, it loads all records from MySQL into memory. For every
add, update or delete, it changes MySQL first and updates its own copy only if
MySQL accepts the change. This keeps the screen and the database consistent.