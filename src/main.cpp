/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         main.cpp
 * Compilation:  g++ -std=c++11 -Wall src/ *.cpp -o project
 * Description:  This is the main function for the Gradebook Calculator program. This program will give a menu that will give 
 *               the user the option to load a grade file, list the grades in the file, show the overall grades in the course, 
 *               add a grade to the file, and generate a report card file.
*/

#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
#include "GradeItem.h"
#include "Homework.h"
#include "Exam.h"
#include "Lab.h"
#include "InClass.h"
#include "GradeBook.h"

const string reportFolder = "docs/";
const string reportTxt = "_report_card.txt";

int getChoice() {
    int choice;
    if (!(cin >> choice)) {
        if (cin.eof()) {
            return 6; 
        }
        cin.clear();
        cin.ignore(1000, '\n');
        return -1;
    }
    return choice;
}

void addNewItem(GradeBook& book, string filename) {
    char type;
    string name;
    double score;
    double maxscore;
    int other = 0;

    cout << "Type (Homework (H), Lab (L), In-Class activity (I), Exam (E)): ";
    cin >> type;
    cout << "Name: ";
    cin >> name;
    cout << "Score: ";
    cin >> score;
    cout << "Maximum Score: ";
    cin >> maxscore;
    if (type == 'E') {
        cout << "Did student correctly answer the bonus question? (1 for yes, 0 for no): ";
        cin >> other;
    }
    if (type == 'H') {
        cout << "Was Homework handed in late? (1 for yes, 0 for no): ";
        cin >> other;
    }
    if (type == 'I') {
        cout << "Did the student attend the class in which the in-class activity took place? (1 for yes, 0 for no): ";
        cin >> other;
    }

    if (!cin) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid item input." << endl;
        return;
    }

    if (!book.addItem(type, name, score, maxscore, other)) {
        cout << "Failed to add item." << endl;
        return;
    }
    cout << "Item added successfully." << endl;

    if (filename != "") {
        book.appendToFile(filename, type, name, score, maxscore, other);
    }
}

int main()
{
    GradeBook book;
    string filename = "";
    int choice = 0;
    
    while (choice != 6) {
        cout << endl;
        cout << "---------------- Gradebook Calculator Menu ----------------" << endl;
        cout << "1) Load grade file" << endl;
        cout << "2) List grade items" << endl;
        cout << "3) Show course grade" << endl;
        cout << "4) Add a grade item to grade file" << endl;
        cout << "5) Write student report card" << endl;
        cout << "6) Quit" << endl;
        cout << "Enter choice number: ";
        choice = getChoice();

        if (choice == 1) {
            string name;
            cout << "File name: ";
            cin >> name; 
            if (book.loadFile(name)) {
                filename = name;
            }
        }
        else if (choice == 2) {
            for (int i = 0; i < book.getCount(); i++) {
                cout << fixed << setprecision(2) << book[i] << endl;
            }
        }
        else if (choice == 3) {
            if (book.getCount() == 0) {
                cout << "No grades yet." << endl;
            }
            else {
                cout << "Homework: " << fixed << setprecision(2) << book.GradeAverage('H') << "%" << endl;
                cout << "Labs: " << fixed << setprecision(2) << book.GradeAverage('L') << "%" << endl;
                cout << "In-Class Activities: " << fixed << setprecision(2) << book.GradeAverage('I') << "%" << endl;
                cout << "Exams: " << fixed << setprecision(2) << book.GradeAverage('E') << "%" << endl;
                cout << "Overall Grade: " << fixed << setprecision(2) << book.courseGrade() << "%" << endl;
                cout << "Letter Grade: " << book.letter(book.letterGrade(book.courseGrade())) << endl;
            }
        }
        else if (choice == 4) {
            addNewItem(book, filename);
        }
        else if (choice == 5) {
            string student;
            cout << "Enter name of student: ";
            cin >> student;
            string ReportName = reportFolder + student + reportTxt;
            if (book.writeReport(ReportName)) {
                cout << "Report Card available in " << ReportName << endl;
            }
        }
        else if (choice == 6) {
            cout << "Quitting..." << endl;
        }
        else {
            cout << "Please enter a number between 1 and 6" << endl;
        }
    }
    return 0;
}
