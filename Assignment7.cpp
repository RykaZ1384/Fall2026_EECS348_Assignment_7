/*
 Program: Assignment7.cpp
 Description: Creates five Assignment 7 MySQL tables using the supplied SQL
              definitions/data and executes twelve requested database queries.
 Inputs: KU MySQL login suffix, assigned database name, password at runtime.
 Outputs: Numbered questions and formatted SQL result tables; SQL error messages.
 Author: Raika Zolfagharimanesh
 Creation date: November 5, 2026
 Collaborators: None reported; update this field if applicable.
 AI sources: OpenAI ChatGPT (GPT-6), generated database classes, query logic,
             SQL initialization embedding, result formatting, and comments.
             Source data: user-supplied Assignment7SQLTables.zip.
 AI disclosure: The entire program below was AI-generated based on the user's
                requirements and the five supplied SQL files.
*/
#include <iostream>
#include <iomanip>
#include <memory>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cctype>
#include <termios.h>
#include <unistd.h>
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <cppconn/resultset_metadata.h>
#include <cppconn/exception.h>

using namespace std;

// AI-generated: Owns the connection and closes it automatically on destruction.
class DatabaseConnection {
    unique_ptr<sql::Connection> connection;
public:
    DatabaseConnection(const string& username, const string& password,
                       const string& database) {
        sql::mysql::MySQL_Driver* driver = sql::mysql::get_mysql_driver_instance();
        connection.reset(driver->connect("tcp://mysql.eecs.ku.edu:3306", username, password));
        connection->setSchema(database);
    }
    sql::Connection& get() { return *connection; }
};

// AI-generated: Runs the exact CREATE and INSERT statements supplied in the ZIP,
// with only the five table identifiers changed to their Assignment 7 names.
class TableManager {
    sql::Connection& db;
    void execute(const string& sqlText) {
        unique_ptr<sql::Statement> stmt(db.createStatement());
        stmt->execute(sqlText);
    }
public:
    explicit TableManager(sql::Connection& connection) : db(connection) {}

    void recreateTables() {
        // Rebuilding these five tables prevents duplicates on repeated runs.
        // IMPORTANT: This deletes any prior changes made to Assignment 7 tables.
        const char* drops[] = {"Enrollment7", "Offering7", "Course7", "Faculty7", "Student7"};
        for (const char* name : drops) execute(string("DROP TABLE IF EXISTS ") + name);
        const vector<string> setup = {
            R"A7SQL(CREATE TABLE Student7 (StdNo CHAR(11), StdFirstName VARCHAR(50), StdLastName VARCHAR(50), StdCity VARCHAR(50), StdState CHAR(2), StdZip CHAR(10), StdMajor CHAR(6), StdClass	CHAR(6), StdGPA	DECIMAL(3,2) DEFAULT 0,	PRIMARY KEY (StdNo)))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('123-45-6789', 'HOMER', 'WELLS', 'SEATTLE', 'WA', 'IS', 'FR', 3.00, '98121-1111'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('124-56-7890', 'BOB', 'NORBERT', 'BOTHELL', 'WA', 'FIN', 'JR', 2.70, '98011-2121'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('234-56-7890', 'CANDY', 'KENDALL', 'TACOMA', 'WA', 'ACCT', 'JR', 3.50, '99042-3321'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('345-67-8901', 'WALLY', 'KENDALL', 'SEATTLE', 'WA', 'IS', 'SR', 2.80, '98123-1141'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('456-78-9012', 'JOE', 'ESTRADA', 'SEATTLE', 'WA', 'FIN', 'SR', 3.20, '98121-2333'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('567-89-0123', 'MARIAH', 'DODGE', 'SEATTLE', 'WA', 'IS', 'JR', 3.60, '98114-0021'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('678-90-1234', 'TESS', 'DODGE', 'REDMOND', 'WA', 'ACCT', 'SO', 3.30, '98116-2344'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('789-01-2345', 'ROBERTO', 'MORALES', 'SEATTLE', 'WA', 'FIN', 'JR', 2.50, '98121-2212'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('876-54-3210', 'CRISTOPHER', 'COLAN', 'SEATTLE', 'WA', 'IS', 'SR', 4.00, '98114-1332'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('890-12-3456', 'LUKE', 'BRAZZI', 'SEATTLE', 'WA', 'IS', 'SR', 2.20, '98116-0021'))A7SQL",
            R"A7SQL(INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('901-23-4567', 'WILLIAM', 'PILGRIM', 'BOTHELL', 'WA', 'IS', 'SO', 3.80, '98113-1885'))A7SQL",
            R"A7SQL(CREATE TABLE Faculty7 (FacNo	CHAR(11), FacFirstName VARCHAR(30), FacLastName	VARCHAR(30), FacCity VARCHAR(30),FacState CHAR(2), FacDept CHAR(10), FacRank CHAR(4), FacSalary	DECIMAL(10,2), FacSupervisor CHAR(11), FacHireDate	DATE, FacZipCode CHAR(10), PRIMARY KEY (FacNo)))A7SQL",
            R"A7SQL(INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('543-21-0987', 'VICTORIA', 'EMMANUEL', 'BOTHELL', 'WA', 'MS','PROF', 120000.0, NULL, '2008-04-15', '98011-2242'))A7SQL",
            R"A7SQL(INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('765-43-2109', 'NICKI', 'MACON', 'BELLEVUE', 'WA', 'FIN', 'PROF', 65000.00, NULL, '2009-04-11', '98015-9945'))A7SQL",
            R"A7SQL(INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('654-32-1098', 'LEONARD', 'FIBON', 'SEATTLE', 'WA', 'MS', 'ASSC', 70000.00, '543-21-0987', '2006-05-01', '98121-0094'))A7SQL",
            R"A7SQL(INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('098-76-5432', 'LEONARD', 'VINCE', 'SEATTLE', 'WA', 'MS', 'ASST', 35000.00, '654-32-1098', '2007-04-10', '98111-9921'))A7SQL",
            R"A7SQL(INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('876-54-3210', 'CRISTOPHER', 'COLAN', 'SEATTLE', 'WA', 'MS', 'ASST', 40000.00, '654-32-1098', '2011-03-01', '98114-1332'))A7SQL",
            R"A7SQL(INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('987-65-4321', 'JULIA', 'MILLS', 'SEATTLE', 'WA', 'FIN', 'ASSC', 75000.00, '765-43-2109', '2012-03-15', '98114-9954'))A7SQL",
            R"A7SQL(CREATE TABLE Course7 (CourseNo CHAR(6), CrsDesc VARCHAR(50), CrsUnits INTEGER, PRIMARY KEY (CourseNo)))A7SQL",
            R"A7SQL(INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('FIN300', 'FUNDAMENTALS OF FINANCE', 4))A7SQL",
            R"A7SQL(INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('FIN450', 'PRINCIPLES OF INVESTMENTS', 4))A7SQL",
            R"A7SQL(INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('FIN480', 'CORPORATE FINANCE', 4))A7SQL",
            R"A7SQL(INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('IS320', 'FUNDAMENTALS OF BUSINESS PROGRAMMING', 4))A7SQL",
            R"A7SQL(INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('IS460', 'SYSTEMS ANALYSIS', 4))A7SQL",
            R"A7SQL(INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('IS470', 'BUSINESS DATA COMMUNICATIONS', 4))A7SQL",
            R"A7SQL(INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('IS480', 'FUNDAMENTALS OF DATABASE MANAGEMENT', 4))A7SQL",
            R"A7SQL(CREATE TABLE Offering7 (OfferNo INTEGER, CourseNo CHAR(6), OffTerm CHAR(6), OffYear INTEGER, OffLocation VARCHAR(30), OffTime VARCHAR(10), FacNo CHAR(11), OffDays CHAR(6) DEFAULT 'MW', PRIMARY KEY (OfferNo)))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (1111, 'IS320', 'SUMMER', 2020, 'BLM302', '10:30:00', NULL, 'MW'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (1234, 'IS320', 'FALL', 2019, 'BLM302', '10:30:00', '098-76-5432', 'MW'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (2222, 'IS460', 'SUMMER', 2019, 'BLM412', '13:30:00', NULL, 'TTH'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (3333, 'IS320', 'SPRING', 2020, 'BLM214', '08:30:00', '098-76-5432', 'MW'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (4321, 'IS320', 'FALL', 2019, 'BLM214', '15:30:00', '098-76-5432', 'TTH'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (4444, 'IS320', 'WINTER', 2020, 'BLM302', '15:30:00', '543-21-0987', 'TTH'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (5555, 'FIN300', 'WINTER', 2020, 'BLM207', '08:30:00', '765-43-2109', 'MW'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (5678, 'IS480', 'WINTER', 2020, 'BLM302', '10:30:00', '987-65-4321', 'MW'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (5679, 'IS480', 'SPRING', 2020, 'BLM412', '15:30:00', '876-54-3210', 'TTH'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (6666, 'FIN450', 'WINTER', 2020, 'BLM212', '10:30:00', '987-65-4321', 'TTH'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (7777, 'FIN480', 'SPRING', 2020, 'BLM305', '13:30:00', '765-43-2109', 'MW'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (8888, 'IS320', 'SUMMER', 2020, 'BLM405', '13:30:00', '654-32-1098', 'MW'))A7SQL",
            R"A7SQL(INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (9876, 'IS460', 'SPRING', 2020, 'BLM307', '13:30:00', '654-32-1098', 'TTH'))A7SQL",
            R"A7SQL(CREATE TABLE Enrollment7 (OfferNo INTEGER, StdNo CHAR(11), EnrGrade DECIMAL(3,2), PRIMARY KEY (OfferNo, StdNo)))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '123-45-6789', 3.30))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '234-56-7890', 3.50))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '345-67-8901', 3.20))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '456-78-9012', 3.10))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '567-89-0123', 3.80))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '678-90-1234', 3.40))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '123-45-6789', 3.50))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '124-56-7890', 3.20))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '789-01-2345', 3.50))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '876-54-3210', 3.10))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '890-12-3456', 3.40))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '901-23-4567', 3.10))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5555, '123-45-6789', 3.20))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5555, '124-56-7890', 2.70))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '123-45-6789', 3.20))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '234-56-7890', 2.80))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '345-67-8901', 3.30))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '456-78-9012', 3.40))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '567-89-0123', 2.60))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '123-45-6789', 2.00))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '124-56-7890', 3.70))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '678-90-1234', 3.30))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '789-01-2345', 3.80))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '890-12-3456', 2.90))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '901-23-4567', 3.10))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (6666, '234-56-7890', 3.10))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (6666, '567-89-0123', 3.60))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (7777, '876-54-3210', 3.40))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (7777, '890-12-3456', 3.70))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (7777, '901-23-4567', 3.40))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '124-56-7890', 3.50))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '234-56-7890', 3.20))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '345-67-8901', 3.20))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '456-78-9012', 3.40))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '567-89-0123', 2.60))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '678-90-1234', 3.30))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '901-23-4567', 4.00))A7SQL",
            R"A7SQL(INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1111, '901-23-4567', 0.00))A7SQL"
        };
        // Each statement is executed individually for compatibility with Connector/C++.
        for (size_t i = 0; i < setup.size(); ++i) {
            try { execute(setup[i]); }
            catch (const sql::SQLException& e) {
                throw runtime_error("Setup SQL statement " + to_string(i + 1) +
                                    " failed: " + e.what());
            }
        }
        cout << "Created and populated the five Assignment 7 tables.\n";
    }
};

// AI-generated: Prints any SELECT result using its metadata, including SELECT *.
class ResultPrinter {
public:
    static void print(sql::ResultSet& rs) {
        sql::ResultSetMetaData* meta = rs.getMetaData();
        const int cols = meta->getColumnCount();
        vector<string> headers;
        vector<vector<string> > rows;
        vector<size_t> widths;
        for (int c = 1; c <= cols; ++c) {
            headers.push_back(meta->getColumnLabel(c));
            widths.push_back(headers.back().size());
        }
        while (rs.next()) {
            vector<string> row;
            for (int c = 1; c <= cols; ++c) {
                string value = rs.isNull(c) ? "NULL" : rs.getString(c);
                widths[c - 1] = max(widths[c - 1], value.size());
                row.push_back(value);
            }
            rows.push_back(row);
        }
        auto border = [&]() {
            cout << '+';
            for (size_t w : widths) cout << string(w + 2, '-') << '+';
            cout << '\n';
        };
        border();
        cout << '|';
        for (int c = 0; c < cols; ++c)
            cout << ' ' << left << setw(static_cast<int>(widths[c])) << headers[c] << " |";
        cout << '\n';
        border();
        for (const auto& row : rows) {
            cout << '|';
            for (int c = 0; c < cols; ++c)
                cout << ' ' << left << setw(static_cast<int>(widths[c])) << row[c] << " |";
            cout << '\n';
        }
        border();
        cout << rows.size() << " row(s).\n";
    }
};

// AI-generated: Executes and labels the twelve assignment questions.
class QueryRunner {
    sql::Connection& db;
    void selectAndPrint(const string& query) {
        unique_ptr<sql::Statement> stmt(db.createStatement());
        unique_ptr<sql::ResultSet> rs(stmt->executeQuery(query));
        ResultPrinter::print(*rs);
    }
    void changeData(const string& query) {
        unique_ptr<sql::Statement> stmt(db.createStatement());
        stmt->executeUpdate(query);
    }
public:
    explicit QueryRunner(sql::Connection& connection) : db(connection) {}

    void runAll(const string& bobZip) {
        const vector<string> questions = {
            R"A7SQL(Retrieve all student information for students whose major is IS.)A7SQL",
            R"A7SQL(Retrieve the student numbers (StdNo) of students who enrolled in more than two courses.)A7SQL",
            R"A7SQL(Retrieve the first and last names of professors who have been employed for more than 15 years as of 2025, including those hired in 2010 or earlier.)A7SQL",
            R"A7SQL(Retrieve all course numbers offered in Summer 2020.)A7SQL",
            R"A7SQL(Retrieve the first and last names of professors who live in ZIP code 98114.)A7SQL",
            R"A7SQL(Retrieve the second-highest GPA from the Student table.)A7SQL",
            R"A7SQL(Retrieve the first and last names of individuals who appear in both Student and Faculty.)A7SQL",
            R"A7SQL(Retrieve student numbers, first and last names, and the number of courses selected by each student.)A7SQL",
            R"A7SQL(Retrieve the first and last names and salaries of the three highest-paid professors.)A7SQL",
            R"A7SQL(Insert a new junior CS student named ALICE SMITH from TOPEKA, KS, ZIP 66610-1234, student number 888-88-8888, GPA 3.85. Then display the updated Student table using SELECT *.)A7SQL",
            R"A7SQL(Retrieve all student information for students who have no records in the Enrollment table.)A7SQL",
            R"A7SQL(Update BOB NORBERT's city to Overland Park, state to KS, and ZIP code. Then display the updated Student table using SELECT *.)A7SQL"
        };
        const vector<string> selects = {
            R"A7SQL(SELECT * FROM Student7 WHERE StdMajor = 'IS' ORDER BY StdNo)A7SQL",
            R"A7SQL(SELECT StdNo FROM Enrollment7 GROUP BY StdNo HAVING COUNT(DISTINCT OfferNo) > 2 ORDER BY StdNo)A7SQL",
            R"A7SQL(SELECT FacFirstName, FacLastName FROM Faculty7 WHERE FacHireDate < '2011-01-01' ORDER BY FacLastName, FacFirstName)A7SQL",
            R"A7SQL(SELECT DISTINCT CourseNo FROM Offering7 WHERE OffTerm = 'SUMMER' AND OffYear = 2020 ORDER BY CourseNo)A7SQL",
            R"A7SQL(SELECT FacFirstName, FacLastName FROM Faculty7 WHERE FacZipCode LIKE '98114%' ORDER BY FacLastName, FacFirstName)A7SQL",
            R"A7SQL(SELECT DISTINCT StdGPA AS SecondHighestGPA FROM Student7 ORDER BY StdGPA DESC LIMIT 1 OFFSET 1)A7SQL",
            R"A7SQL(SELECT DISTINCT s.StdFirstName, s.StdLastName FROM Student7 s INNER JOIN Faculty7 f ON s.StdNo = f.FacNo ORDER BY s.StdLastName, s.StdFirstName)A7SQL",
            R"A7SQL(SELECT s.StdNo, s.StdFirstName, s.StdLastName, COUNT(DISTINCT e.OfferNo) AS CoursesSelected FROM Student7 s LEFT JOIN Enrollment7 e ON s.StdNo = e.StdNo GROUP BY s.StdNo, s.StdFirstName, s.StdLastName ORDER BY s.StdNo)A7SQL",
            R"A7SQL(SELECT FacFirstName, FacLastName, FacSalary FROM Faculty7 ORDER BY FacSalary DESC, FacLastName, FacFirstName LIMIT 3)A7SQL",
            R"A7SQL(SELECT * FROM Student7 ORDER BY StdNo)A7SQL",
            R"A7SQL(SELECT s.* FROM Student7 s LEFT JOIN Enrollment7 e ON s.StdNo = e.StdNo WHERE e.StdNo IS NULL ORDER BY s.StdNo)A7SQL",
            R"A7SQL(SELECT * FROM Student7 ORDER BY StdNo)A7SQL"
        };
        for (int i = 0; i < 12; ++i) {
            cout << "\n============================================================\n";
            cout << "QUERY " << (i + 1) << "\n" << questions[i] << "\n";
            cout << "============================================================\n";
            try {
                if (i == 9) {
                    // Question 10: only insert Alice if she is not already present.
                    changeData("INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, "
                               "StdCity, StdState, StdZip, StdMajor, StdClass, StdGPA) "
                               "SELECT '888-88-8888', 'ALICE', 'SMITH', 'TOPEKA', 'KS', "
                               "'66610-1234', 'CS', 'JR', 3.85 "
                               "WHERE NOT EXISTS (SELECT 1 FROM Student7 "
                               "WHERE StdNo = '888-88-8888')");
                }
                if (i == 11) {
                    // Question 12: prompt for the missing ZIP instead of inventing it.
                    // PreparedStatement safely binds the user-supplied ZIP.
                    if (bobZip.empty()) {
                        changeData("UPDATE Student7 SET StdCity = 'Overland Park', "
                                   "StdState = 'KS' WHERE StdNo = '124-56-7890'");
                        cout << "WARNING: New ZIP not supplied; ZIP update incomplete.\n";
                    } else {
                        unique_ptr<sql::PreparedStatement> update(db.prepareStatement(
                            "UPDATE Student7 SET StdCity = 'Overland Park', "
                            "StdState = 'KS', StdZip = ? WHERE StdNo = '124-56-7890'"));
                        update->setString(1, bobZip);
                        update->executeUpdate();
                    }
                }
                selectAndPrint(selects[i]);
            } catch (const sql::SQLException& e) {
                cerr << "SQL error in query " << (i + 1) << ": " << e.what()
                     << " (error code " << e.getErrorCode() << ")\n";
                throw; // Stop instead of silently submitting incomplete results.
            }
        }
    }
};

int main() {
    try {
        string login, database, password;
        cout << "KU login ID (without 348f26_): ";
        getline(cin, login);
        cout << "Assigned MySQL database name: ";
        getline(cin, database);
        cout << "MySQL password: " << flush;
        // Disable terminal echo when running interactively on KU Cycle.
        termios oldSettings;
        bool hidden = isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &oldSettings) == 0;
        if (hidden) {
            termios newSettings = oldSettings;
            newSettings.c_lflag &= ~ECHO;
            tcsetattr(STDIN_FILENO, TCSANOW, &newSettings);
        }
        getline(cin, password);
        if (hidden) {
            tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
            cout << '\n';
        }
        if (login.empty() || database.empty() || password.empty()) {
            cerr << "Login ID, database name, and password are required.\n";
            return 1;
        }
        // The course-specific MySQL username prefix is supplied by the assignment.
        DatabaseConnection connection("348f26_" + login, password, database);
        // The assignment does not specify Bob's new ZIP. Require an explicit
        // value rather than silently leaving the old Washington ZIP in place.
        string bobZip;
        cout << "New ZIP for BOB NORBERT (press Enter if instructor has not specified): ";
        getline(cin, bobZip);
        auto isDigit = [](char c) { return c >= '0' && c <= '9'; };
        bool validZip = bobZip.empty() || bobZip.size() == 5 || bobZip.size() == 10;
        if (validZip) {
            for (size_t i = 0; i < bobZip.size(); ++i) {
                if (i == 5 && bobZip.size() == 10) {
                    if (bobZip[i] != '-') validZip = false;
                } else if (!isDigit(bobZip[i])) validZip = false;
            }
        }
        if (!validZip) {
            cerr << "Enter a 5-digit or ZIP+4 code, or leave blank if unspecified.\n";
            return 1;
        }
        TableManager tables(connection.get());
        tables.recreateTables();
        QueryRunner runner(connection.get());
        runner.runAll(bobZip);
        cout << "\nAll 12 queries completed.\n";
        return 0;
    } catch (const sql::SQLException& e) {
        cerr << "MySQL error: " << e.what() << " (error code "
             << e.getErrorCode() << ")\n";
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << '\n';
    }
    return 1;
}
