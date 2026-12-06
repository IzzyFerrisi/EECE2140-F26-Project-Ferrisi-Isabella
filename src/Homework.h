/*
 * Author:       Isabella Ferrisi
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - GradeBook Calculator
 * File:         Homework.h
 * Description:  Class definition of class Homework derived from base class GradeItem.
*/

#ifndef HOMEWORK_H // if homework.h is not defined
#define HOMEWORK_H // define homework.h

#include <iostream>
#include <string>
using namespace std;
#include "GradeItem.h"

class Homework : public GradeItem // Homework class definition derived from base class GradeItem
{
public:
    Homework(string name, double Score, double MaxScore, bool isLate); // constructor of Homework class
    double percent() const override; // override percent function to calculate percentage
    GradeItem* clone() const override; // override clone function to clone the object
private:
    bool late; // variable to say whether the homework was submitted late or not
};
#endif // end if defined