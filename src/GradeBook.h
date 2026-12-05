/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         GradeBook.h
 * Compilation:  g++ -std=c++11 -Wall src/GradeBook.cpp -o project
 * Description:  Class definition for class GradeBook
*/

#ifndef GRADEBOOK_H // if gradebook.h is not defined
#define GRADEBOOK_H // define gradebook.h

#include <iostream>
#include <vector>
#include <string>
using namespace std;
#include "GradeItem.h" // including gradeitem class header

enum LetterGrade {A, B, C, D, F}; // letter grade categories

class GradeBook
{
public:
    GradeBook(); // constructor
    ~GradeBook(); // destructor
    GradeBook(const GradeBook& other); // copy constructor
    GradeBook& operator=(const GradeBook& other); // assignment operator

    bool loadFile(string filename); // load grades from the file
    bool addItem(char type, string name, double score, double maxscore, int other); // creates an item
    bool appendToFile(string filename, char type, string name, double score, double maxscore, int other) const; // appends an item into the file

    double GradeAverage(char type) const; // calculates the average percent of Homework, Lab, Inclass, and Exam
    double courseGrade() const; // calculates the overall course grade
    LetterGrade letterGrade(double p) const; // converts percent into letter grade
    string letter(LetterGrade g) const; // converts letter grade to string

    bool writeReport(string filename) const; // writes a report card file

    int getCount() const; // returns the number of grade items
    const GradeItem& operator[](int index) const; // overload [] operator

private:
    vector<GradeItem*> items; // items in this gradebook
    vector<char> types; // types of each grade item

    void clear(); // deleted all the items
    void copyFrom(const GradeBook& other); // deep copy with a clone()
};
#endif // end if defined