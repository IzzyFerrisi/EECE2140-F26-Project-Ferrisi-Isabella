/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         InClass.h
 * Compilation:  g++ -std=c++11 -Wall src/InClass.cpp -o project
 * Description:  Class definition for class InClass derived from base class GradeItem
*/

#ifndef INCLASS_H // if inclass.h is not defined
#define INCLASS_H // define inclass.h

#include <iostream>
#include <string>
using namespace std;
#include "GradeItem.h"

class InClass : public GradeItem // InClass class definition derived from base class GradeItem
{
public:
    InClass(string name, double Score, double MaxScore, bool present); // constructor of InClass class
    double percent() const override; // override percent function to calculate percentage
    GradeItem* clone() const override; // override clone function to clone the object
private:
    bool wasPresent; // true is student attended class in whcih in class activity took place
};
#endif // end if defined