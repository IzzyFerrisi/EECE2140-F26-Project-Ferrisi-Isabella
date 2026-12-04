/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         Lab.h
 * Compilation:  g++ -std=c++11 -Wall src/Lab.cpp -o project
 * Description:  Class definition for class Lab derived from base class GradeItem
*/

#ifndef LAB_H // if lab.h is not defined
#define LAB_H // define lab.h

#include <iostream>
#include <string>
using namespace std;
#include "GradeItem.h"

class Lab : public GradeItem // Lab class definition derived from base class GradeItem
{
public:
    Lab(string name, double Score, double MaxScore); // constructor of Lab class
    double percent() const override; // override percent function to calculate percentage
    GradeItem* clone() const override; // override clone function to clone the object
};
#endif // end if defined