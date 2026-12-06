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

const double Homework_weight = 0.30;
const double Lab_weight = 0.20;
const double InClass_weight = 0.15;
const double Exam_weight = 0.35;

const double A_cutoff = 90.0;
const double B_cutoff = 75.0;
const double C_cutoff = 60.0;
const double D_cutoff = 50.0;

GradeBook::GradeBook() {
}

GradeBook::~GradeBook() {
    clear();
}

GradeBook::GradeBook(const GradeBook& other) {
    copyFrom(other);
}

GradeBook& GradeBook::operator=(const GradeBook& other) {
    if (this != &other) {
        clear();
        copyFrom(other);
    }
    return *this;
}

void GradeBook::clear() {
    for (int i = 0; i < getCount(); i++) {
        delete items[i];
    }
    items.clear();
    types.clear();
}

void GradeBook::copyFrom(const GradeBook& other) {
    for (int i = 0; i < other.getCount(); i++) {
        items.push_back(other.items[i]->clone());
        types.push_back(other.types[i]);
    }
}

bool GradeBook::addItem(char type, string name, double score, double maxscore, int other) {
    if (maxscore <= 0.0 || score < 0.0) {
        return false;
    }
    if (type != 'L' && other != 0 && other != 1) {
        return false;
    }
    if (type == 'H'){
        items.push_back(new Homework(name, score, maxscore, other == 1));
    }
    else if (type == 'L') {
        items.push_back(new Lab(name, score, maxscore));
    }
    else if (type == 'I') {
        items.push_back(new InClass(name, score, maxscore, other == 1));
    }
    else if (type == 'E') {
        items.push_back(new Exam(name, score, maxscore, other == 1));
    }
    else {
        return false;
    }
    types.push_back(type); // keep types in step with items
    return true;
}

bool GradeBook::loadFile(string filename) {
    ifstream file(filename.c_str());
    if (!file) {
        cout << "Error opening file: " << filename << endl;
        return false;
    }

    clear();

    string line;
    int linenumber = 0;
    while (getline(file, line)){
        linenumber++;
        istringstream in(line);
        char type;
        string name;
        double score, maxscore;
        int other = 0;

        bool valid = (in >> type >> name >> score >> maxscore) ? true : false;
        if (valid && type != 'L') {
            valid = (in >> other) ? true : false;
        }
        if (!valid || !addItem(type, name, score, maxscore, other)) {
            cout << "Line " << linenumber << ": invalid input (skipped)" << endl;
        }
    }
    return true;
}

bool GradeBook::appendToFile(string filename, char type, string name, double score, double maxscore, int other) const {
    ofstream file(filename.c_str(), ios::app);
    if (!file) {
        cout << "Error opening file: " << filename << endl;
        return false;
    }

    file << '\n' << type << " " << name << " " << score << " " << maxscore;
    if (type != 'L') {
        file << " " << other;
    }
    file << endl;

    return true;
}

double GradeBook::GradeAverage(char type) const {
    double total = 0.0;
    int count = 0;
    for (int i = 0; i < getCount(); i++) {
        if (types[i] == type) {
            total = total + items[i]->percent();
            count++;
        }
    }
    if (count == 0) {
        return 0.0;
    }
    return total / count;
}

double GradeBook::courseGrade() const {
    return GradeAverage('H') * Homework_weight
        + GradeAverage('L') * Lab_weight
        + GradeAverage('I') * InClass_weight
        + GradeAverage('E') * Exam_weight;
}

LetterGrade GradeBook::letterGrade(double p) const {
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

string GradeBook::letter(LetterGrade g) const {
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

bool GradeBook::writeReport(string filename) const {
    ofstream out(filename.c_str());
    if (!out) {
        cout << "Error opening file: " << filename << endl;
        return false;
    }

    out << "---------------- Report Card ----------------" << endl;
    out << "Course Grade Averages:" << endl;
    out << "Homework: " << fixed << setprecision(2) << GradeAverage('H') << "%" << endl;
    out << "Labs: " << fixed << setprecision(2) << GradeAverage('L') << "%" << endl;
    out << "In-class: " << fixed << setprecision(2) << GradeAverage('I') << "%" << endl;
    out << "Exams: " << fixed << setprecision(2) << GradeAverage('E') << "%" << endl;
    out << "Overall Course Grade: " << fixed << setprecision(2) << courseGrade() << "%" << endl;
    out << "Letter Grade: " << letter(letterGrade(courseGrade())) << endl;
    out << endl;
    for (int i = 0; i < getCount(); i++) {
        out << types[i] << " " << *items[i] << endl;
    }
    return true;
}

int GradeBook::getCount() const {
    return (int)items.size();
}

const GradeItem& GradeBook::operator[](int index) const {
    return *items[index];
}