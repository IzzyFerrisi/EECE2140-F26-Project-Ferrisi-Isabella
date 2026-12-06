/*
 * Author:       Isabella Ferrisi
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - GradeBook Calculator
 * File:         Exam.h
 * Description:  Header file for class definition for class Exam derived from base class GradeItem.
*/

#ifndef EXAM_H // if exam.h is not defined
#define EXAM_H // define exam.h

#include <iostream>
#include <string>
using namespace std;
#include "GradeItem.h"

class Exam : public GradeItem // Exam class definition derived from base class GradeItem
{
public:
    Exam(string name, double Score, double MaxScore, bool bonus); // constructor of Exam class
    double percent() const override; // override percent function to calculate percentage
    GradeItem* clone() const override; // override clone function to clone the object
private:
    bool hasBonus; // true if student got bonus question correct
};
#endif // end if defined