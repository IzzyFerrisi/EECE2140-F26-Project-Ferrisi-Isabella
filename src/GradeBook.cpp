/*
 * Author:       Isabella Ferrisi
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - GradeBook Calculator
 * File:         GradeBook.cpp
 * Description:  Implementation for class GradeBook. Takes all grade items and processes each ones specific rules. Loads the Grade 
 *               files, creates and appends new items to file, computes averages for each item type, computes weight of each 
 *               grade item, the letter grade, and writes the the report card. Defines operator[].  
*/

#include <fstream>
#include <sstream>
#include <iomanip>
#include "GradeBook.h"
#include "Homework.h"
#include "Lab.h"
#include "InClass.h"
#include "Exam.h"

const double Homework_weight = 0.30; // weight for homework is 30%
const double Lab_weight = 0.20; // weight for lab is 20%
const double InClass_weight = 0.15; // weight for in class acitivity is 15%
const double Exam_weight = 0.35; // weight for exam is 35%

const double A_cutoff = 90.0; // grade cutoff for an A is 90
const double B_cutoff = 75.0; // grade cutoff for a B is 75
const double C_cutoff = 60.0; // grade cutoff for a C is 60
const double D_cutoff = 50.0; // grade cutoff for a D is 50

GradeBook::GradeBook() { // Constructor
}

GradeBook::~GradeBook() { // Destructor
    clear();
}

GradeBook::GradeBook(const GradeBook& other) { // Copy Constructor
    copyFrom(other);
}

GradeBook& GradeBook::operator=(const GradeBook& other) { // Assignment Operator
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

void GradeBook::clear() { // Clear all items and types
    for (int i = 0; i < getCount(); i++) {
        delete items[i];
    }
    items.clear();
    types.clear();
}

void GradeBook::copyFrom(const GradeBook& other) { // Copy items and types from another GradeBook
    for (int i = 0; i < other.getCount(); i++) {
        items.push_back(other.items[i]->clone());
        types.push_back(other.types[i]);
    }
}

bool GradeBook::addItem(char type, string name, double score, double maxscore, int other) { // Add a new grade item to the grade book
    if (maxscore <= 0.0 || score < 0.0) { // if max score is less than or equal to 0 or the score is less than 0
        return false; // return false if invalid input
    }
    if (type != 'L' && other != 0 && other != 1) { // if type is not Lab and other is not a valid bool value
        return false; // return false if invalid input
    }
    if (type == 'H'){ // if type is Homework
        items.push_back(new Homework(name, score, maxscore, other == 1)); // add new Homework item
    }
    else if (type == 'L') { // if type is Lab
        items.push_back(new Lab(name, score, maxscore)); // add new Lab item
    }
    else if (type == 'I') { // if type is In-Class activity
        items.push_back(new InClass(name, score, maxscore, other == 1)); // add new In-Class acitivity item
    }
    else if (type == 'E') { // if type is Exam
        items.push_back(new Exam(name, score, maxscore, other == 1)); // add new Exam item
    }
    else { // if nothing else
        return false; // return false if invalid input
    }
    types.push_back(type); // keep types in step with items
    return true;
}

bool GradeBook::loadFile(string filename) { // bool for loading a file
    ifstream file(filename.c_str()); // input file stream 
    if (!file) { // if file fails to open print error message
        cout << "Error opening file: " << filename << endl;
        return false;
    }

    clear(); // clear existing items

    string line;
    int linenumber = 0;
    while (getline(file, line)){ // while there are lines to read
        linenumber++; // increment line number
        istringstream in(line); // input string stream
        char type;
        string name;
        double score, maxscore;
        int other = 0;

        bool valid = (in >> type >> name >> score >> maxscore) ? true : false; // bool for validating input
        if (valid && type != 'L') { // if input is valid and it is not a Lab
            valid = (in >> other) ? true : false; // valid variable is set based on whether other can be read
        }
        if (!valid || !addItem(type, name, score, maxscore, other)) { // if the input is not valid or the added item is invalid
            cout << "Line " << linenumber << ": invalid input (skipped)" << endl; // print error message
        }
    }
    return true;
}

bool GradeBook::appendToFile(string filename, char type, string name, double score, double maxscore, int other) const { // append to file
    ofstream file(filename.c_str(), ios::app);
    if (!file) { // if file could not be opened print error message
        cout << "Error opening file: " << filename << endl;
        return false;
    }

    file << '\n' << type << " " << name << " " << score << " " << maxscore; // append item information to file
    if (type != 'L') { // if it is not a Lab
        file << " " << other; // append additional information
    }
    file << endl;

    return true;
}

double GradeBook::GradeAverage(char type) const { // calculate average grade for a specific type
    double total = 0.0;
    int count = 0;
    for (int i = 0; i < getCount(); i++) { // for each item in the grade book
        if (types[i] == type) { // if the item is of the specified type
            total = total + items[i]->percent(); // add its percentage to the total
            count++; // increment the count
        }
    }
    if (count == 0) {
        return 0.0;
    }
    return total / count; // return the average
}

double GradeBook::courseGrade() const { // calculate overall course grade
    return GradeAverage('H') * Homework_weight // return the homework grade
        + GradeAverage('L') * Lab_weight // return the lab grade
        + GradeAverage('I') * InClass_weight // return the in-class grade
        + GradeAverage('E') * Exam_weight; // return the exam grade
}

LetterGrade GradeBook::letterGrade(double p) const { // determine letter grade based on percentage
    if (p >= A_cutoff) {
        return A;
    }
    if (p >= B_cutoff) {
        return B;
    }
    if (p >= C_cutoff) {
        return C;
    }
    if (p >= D_cutoff) {
        return D;
    }
    return F;
}

string GradeBook::letter(LetterGrade g) const { // convert letter grade to string
    if (g == A) {
        return "A";
    }
    if (g == B) {
        return "B";
    }
    if (g == C) {
        return "C";
    }
    if (g == D) {
        return "D";
    }
    return "F";
}

bool GradeBook::writeReport(string filename) const { // write a report card to a file
    ofstream out(filename.c_str());
    if (!out) { // if the file could not be opened print error message
        cout << "Error opening file: " << filename << endl;
        return false;
    }

    out << "---------------- Report Card ----------------" << endl; // writing the report card file
    out << "Course Grade Averages:" << endl;
    out << "Homework: " << fixed << setprecision(2) << GradeAverage('H') << "%" << endl;
    out << "Labs: " << fixed << setprecision(2) << GradeAverage('L') << "%" << endl;
    out << "In-class: " << fixed << setprecision(2) << GradeAverage('I') << "%" << endl;
    out << "Exams: " << fixed << setprecision(2) << GradeAverage('E') << "%" << endl;
    out << "Overall Course Grade: " << fixed << setprecision(2) << courseGrade() << "%" << endl;
    out << "Letter Grade: " << letter(letterGrade(courseGrade())) << endl;
    out << endl;
    for (int i = 0; i < getCount(); i++) { // for each item in the grade book
        out << types[i] << " " << *items[i] << endl;
    }
    return true;
}

int GradeBook::getCount() const { // get the number of items in the grade book
    return (int)items.size(); // return the size of the items vector
}

const GradeItem& GradeBook::operator[](int index) const { // access a specific grade item
    return *items[index]; // return a reference to the grade item at the specified index
}