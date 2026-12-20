#include <stdio.h>
#include <mysql.h>
#include <time.h>
#include <ctype.h>

int main()
{
    MYSQL *conn;
    MYSQL_RES *res;
    MYSQL_ROW row;

    char name[100];
    char choice;
    char query[500];

    int total = 0;
    int attempted = 0;
    int marks = 0;
    int percentage;

    time_t start, end;

    // Database connection

    conn = mysql_init(NULL);

    if (conn == NULL)
    {
        printf("MySQL initialization failed!");
        return 0;
    }

    if (mysql_real_connect(conn, "localhost", "root",
        "MysqlLearn@123", "mcq_exam_db", 3306, NULL, 0) == NULL)
    {
        printf("Database connection failed!\n");
        printf("%s\n", mysql_error(conn));
        mysql_close(conn);
        return 0;
    }

    printf("Database Connected Successfully!\n");

    printf("\n================================\n");
    printf("     ONLINE MCQ EXAMINATION\n");
    printf("================================\n");

    // Student details

    printf("\nEnter Student Name: ");
    scanf(" %99[^\n]", name);

    // Fetch questions

    if (mysql_query(conn, "SELECT * FROM questions"))
    {
        printf("Error in fetching questions!\n");
        mysql_close(conn);
        return 0;
    }

    res = mysql_store_result(conn);

    if (res == NULL)
    {
        printf("Unable to fetch questions!\n");
        mysql_close(conn);
        return 0;
    }

    total = (int)mysql_num_rows(res);

    if (total == 0)
    {
        printf("No questions available!\n");
        mysql_free_result(res);
        mysql_close(conn);
        return 0;
    }

    printf("\nWelcome %s!\n", name);
    printf("Total Questions: %d\n", total);
    printf("Time Limit: 5 Minutes\n");

    printf("\nExam Started!\n");

    // Start timer

    start = time(NULL);

    // Display MCQ questions

    while ((row = mysql_fetch_row(res)) != NULL)
    {
        printf("\n--------------------------------\n");

        printf("\n%s\n", row[1]);

        printf("A. %s\n", row[2]);
        printf("B. %s\n", row[3]);
        printf("C. %s\n", row[4]);
        printf("D. %s\n", row[5]);

        printf("\nEnter your answer: ");
        scanf(" %c", &choice);

        choice = toupper(choice);

        // Check exam time

        end = time(NULL);

        if (difftime(end, start) >= 300)
        {
            printf("\nTime Over!\n");
            break;
        }

        if (choice != 'A' && choice != 'B' &&
            choice != 'C' && choice != 'D')
        {
            printf("Invalid Option!\n");
            continue;
        }

        attempted++;

        // Check correct answer

        if (choice == row[6][0])
        {
            printf("Correct Answer!\n");
            marks++;
        }
        else
        {
            printf("Wrong Answer!\n");
        }
    }

    // Free database result

    mysql_free_result(res);

    // Calculate percentage

    percentage = (marks * 100) / total;

    // Display examination result

    printf("\n================================\n");
    printf("          EXAM RESULT\n");
    printf("================================\n");

    printf("\nStudent Name: %s", name);
    printf("\nTotal Questions: %d", total);
    printf("\nAttempted Questions: %d", attempted);
    printf("\nCorrect Answers: %d", marks);
    printf("\nWrong / Unanswered: %d", total - marks);
    printf("\nPercentage: %d%%\n", percentage);

    if (percentage >= 40)
    {
        printf("\nResult: PASS\n");
    }
    else
    {
        printf("\nResult: FAIL\n");
    }

    // Save result in MySQL

    sprintf(query,
        "INSERT INTO exam_results "
        "(student_name, total_questions, attempted, marks, percentage) "
        "VALUES ('%s', %d, %d, %d, %d)",
        name, total, attempted, marks, percentage);

    if (mysql_query(conn, query) == 0)
    {
        printf("\nResult Saved Successfully!\n");
    }
    else
    {
        printf("\nError Saving Result!\n");
        printf("%s\n", mysql_error(conn));
    }

    printf("\nThank You for Attending the Exam!\n");

    mysql_close(conn);

    return 0;
}