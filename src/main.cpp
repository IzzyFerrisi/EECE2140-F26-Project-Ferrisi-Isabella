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

const string reportFolder = "docs/"; // will store the printed report to docs folder
const string reportTxt = "_report_card.txt"; // will store the report card in a .txt file

int getChoice() { // get the user's choice from the menu
    int choice;
    if (!(cin >> choice)) { // if the input is not a valid integer
        if (cin.eof()) { // if the end of file is reached
            return 6; // quit the menu
        }
        cin.clear(); // clear the error flag
        cin.ignore(1000, '\n'); // ignore the rest of the line
        return -1; // return an invalid choice
    }
    return choice; // return the valid choice
}

void addNewItem(GradeBook& book, string filename) { // add a new grade item to the grade book
    char type;
    string name;
    double score;
    double maxscore;
    int other = 0;

    cout << "Type (Homework (H), Lab (L), In-Class activity (I), Exam (E)): "; // prompt for the type of grade item
    cin >> type;
    cout << "Name: ";
    cin >> name;
    cout << "Score: ";
    cin >> score;
    cout << "Maximum Score: ";
    cin >> maxscore;
    if (type == 'E') { // if the grade item is an exam ask for bonus question status
        cout << "Did student correctly answer the bonus question? (1 for yes, 0 for no): ";
        cin >> other;
    }
    if (type == 'H') { // if the grade item is a homework ask if it was late
        cout << "Was Homework handed in late? (1 for yes, 0 for no): ";
        cin >> other;
    }
    if (type == 'I') { // if the grade item is an in class activity as if the student was present in the class
        cout << "Did the student attend the class in which the in-class activity took place? (1 for yes, 0 for no): ";
        cin >> other;
    }

    if (!cin) { // if the input is invalid
        cin.clear(); // clear the error flag
        cin.ignore(1000, '\n'); // ignore the rest of the line
        cout << "Invalid item input." << endl; // print error message
        return;
    }

    if (!book.addItem(type, name, score, maxscore, other)) { // if the item could not be added print error message
        cout << "Failed to add item." << endl;
        return;
    }
    cout << "Item added successfully." << endl; // print if the item was added successfully to the file

    if (filename != "") { // if the file name is provided
        book.appendToFile(filename, type, name, score, maxscore, other); // append the item to the file
    }
}

int main()
{
    GradeBook book;
    string filename = ""; // initialize the filename string
    int choice = 0; // initialize the choice variable
    
    while (choice != 6) { // while loop for the Gradebook calculator menu
        cout << endl;
        cout << "---------------- Gradebook Calculator Menu ----------------" << endl;
        cout << "1) Load grade file" << endl;
        cout << "2) List grade items" << endl;
        cout << "3) Show course grade" << endl;
        cout << "4) Add a grade item to grade file" << endl;
        cout << "5) Write student report card" << endl;
        cout << "6) Quit" << endl;
        cout << "Enter choice number: ";
        choice = getChoice(); // the user's choice

        if (choice == 1) { // if the user chooses to load a grade file
            string name;
            cout << "File name: "; // ask user for filename
            cin >> name; 
            if (book.loadFile(name)) { // if the file was loaded successfully
                filename = name; // filename variable is set to the loaded file name
            }
        }
        else if (choice == 2) { // if the user chooses to list grade items
            for (int i = 0; i < book.getCount(); i++) { // list all the grade items 
                cout << fixed << setprecision(2) << book[i] << endl;
            }
        }
        else if (choice == 3) { // if the user chooses to show course grade
            if (book.getCount() == 0) { // if no grades are available print error message
                cout << "No grades yet." << endl;
            }
            else { // otherwise display the grades for each item type
                cout << "Homework: " << fixed << setprecision(2) << book.GradeAverage('H') << "%" << endl;
                cout << "Labs: " << fixed << setprecision(2) << book.GradeAverage('L') << "%" << endl;
                cout << "In-Class Activities: " << fixed << setprecision(2) << book.GradeAverage('I') << "%" << endl;
                cout << "Exams: " << fixed << setprecision(2) << book.GradeAverage('E') << "%" << endl;
                cout << "Overall Grade: " << fixed << setprecision(2) << book.courseGrade() << "%" << endl;
                cout << "Letter Grade: " << book.letter(book.letterGrade(book.courseGrade())) << endl;
            }
        }
        else if (choice == 4) { // if the user chooses to add a new grade item
            addNewItem(book, filename); // call the function to add a new grade item
        }
        else if (choice == 5) { // if the user chooses to write a student report card
            string student; // initialize student name variable
            cout << "Enter name of student: "; // prompt user to enter student name to be used to write the filename of the report card
            cin >> student;
            string ReportName = reportFolder + student + reportTxt; // the file name of the report card 
            if (book.writeReport(ReportName)) { // if the report was written successfully
                cout << "Report Card available in " << ReportName << endl; // display the location of the written report card
            }
        }
        else if (choice == 6) { // if the user chooses to quit the menu
            cout << "Quitting..." << endl;
        }
        else { // if a number that is not an int between 1 and 6 print error message
            cout << "Please enter a number between 1 and 6" << endl;
        }
    }
    return 0;
}
