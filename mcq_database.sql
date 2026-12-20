CREATE DATABASE mcq_exam_db;

USE mcq_exam_db;

CREATE TABLE questions (
    id INT AUTO_INCREMENT PRIMARY KEY,
    question VARCHAR(200),
    option_a VARCHAR(100),
    option_b VARCHAR(100),
    option_c VARCHAR(100),
    option_d VARCHAR(100),
    answer CHAR(1)
);

CREATE TABLE exam_results (
    id INT AUTO_INCREMENT PRIMARY KEY,
    student_name VARCHAR(100),
    total_questions INT,
    attempted INT,
    marks INT,
    percentage FLOAT
);

INSERT INTO questions
(question, option_a, option_b, option_c, option_d, answer)
VALUES
('Which language is used for system programming?',
'C', 'HTML', 'CSS', 'SQL', 'A'),

('Which data structure follows FIFO?',
'Stack', 'Queue', 'Tree', 'Graph', 'B'),

('Which symbol is used to end a C statement?',
':', '.', ';', ',', 'C'),

('Which function is used to print output in C?',
'scanf()', 'printf()', 'main()', 'gets()', 'B'),

('Which of the following is a database?',
'MySQL', 'HTML', 'CSS', 'Windows', 'A');