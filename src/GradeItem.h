/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         GradeItem.h
 * Compilation:  g++ -std=c++11 -Wall src/GradeItem.cpp -o project
 * Description:  Class definition for base class GradeItem (grade with a name, score, max score, and percent)
 *               base class to be inherited by derived classes Homework, Exam, Lab, and InClass
*/

#ifndef GRADEITEM_H // if gradeitem.h is not defined
#define GRADEITEM_H // define gradeitem.h

#include <iostream>
#include <string>
using namespace std;

class GradeItem // GradeItem class definition
{ 
protected:
    string Name; // Name of the grade item
    double Score; // Earned score of the grade item
    double MaxScore; // Max score of the grade item

public:
    GradeItem (string name, double Score, double MaxScore); // constructor of GradeItem class
    virtual ~GradeItem(); // virtual destructor of GradeItem class
    string getName() const; // get name
    double getScore() const; // get score
    double getMaxScore() const; // get max score
    virtual double percent() const = 0; // virtual function to calculate percentage
    virtual GradeItem* clone() const = 0; // virtual function to clone the object
    friend ostream& operator<<(ostream& os, const GradeItem& item); // friend function to overload << operator
};
#endif // end if defined