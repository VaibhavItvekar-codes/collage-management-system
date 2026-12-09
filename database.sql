
CREATE DATABASE IF NOT EXISTS college;
USE college;

DROP TABLE IF EXISTS student;
DROP TABLE IF EXISTS course;
DROP TABLE IF EXISTS employee;

CREATE TABLE employee (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    dept_id INT,
    address VARCHAR(100),
    post VARCHAR(30),
    age INT,
    salary INT,
    phone VARCHAR(10)
);

CREATE TABLE course (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    duration INT,
    fees INT,
    teacher_id INT,
    FOREIGN KEY (teacher_id) REFERENCES employee(id)
);

CREATE TABLE student (
    id INT PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    phone VARCHAR(10),
    year INT,
    course_id INT,
    FOREIGN KEY (course_id) REFERENCES course(id)
);


CREATE USER IF NOT EXISTS 'collegeuser'@'localhost' IDENTIFIED BY 'college123';
CREATE USER IF NOT EXISTS 'collegeuser'@'127.0.0.1' IDENTIFIED BY 'college123';
GRANT ALL PRIVILEGES ON college.* TO 'collegeuser'@'localhost';
GRANT ALL PRIVILEGES ON college.* TO 'collegeuser'@'127.0.0.1';
FLUSH PRIVILEGES;

-- Test data (order matters because of the FOREIGN KEYs:
-- employees first, then courses, then students)

INSERT INTO employee (id, name, dept_id, address, post, age, salary, phone) VALUES
(1, 'Rajesh Patil',  10, 'Panvel',      'Professor',           45, 60000, '9820011111'),
(2, 'Sunita Deshmukh', 10, 'Kharghar',  'Assistant Professor', 38, 48000, '9820022222'),
(3, 'Amit Joshi',    20, 'Navi Mumbai', 'Lecturer',            33, 40000, '9820033333'),
(4, 'Neha Kulkarni', 20, 'Belapur',     'Lab Assistant',       28, 25000, '9820044444'),
(5, 'Vikram Shah',   30, 'Thane',       'Professor',           50, 65000, '9820055555');

INSERT INTO course (id, name, duration, fees, teacher_id) VALUES
(101, 'C Programming',  6,  15000, 1),
(102, 'Database Systems', 6, 18000, 2),
(103, 'Web Development', 9,  25000, 3),
(104, 'Data Structures', 12, 30000, 5);

INSERT INTO student (id, name, phone, year, course_id) VALUES
(1001, 'Aarav Sharma',  '9890000001', 1, 101),
(1002, 'Isha Pawar',    '9890000002', 1, 101),
(1003, 'Rohan Mehta',   '9890000003', 2, 102),
(1004, 'Priya Nair',    '9890000004', 1, 102),
(1005, 'Karan Singh',   '9890000005', 2, 103),
(1006, 'Sneha Gupta',   '9890000006', 3, 103),
(1007, 'Omkar Jadhav',  '9890000007', 1, 104),
(1008, 'Pooja Rane',    '9890000008', 2, 104),
(1009, 'Yash Thakur',   '9890000009', 3, 101),
(1010, 'Meera Iyer',    '9890000010', 2, 102);
