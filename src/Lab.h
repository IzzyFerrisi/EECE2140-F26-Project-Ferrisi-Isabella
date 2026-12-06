/*
 * Author:       Isabella Ferrisi
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - GradeBook Calculator
 * File:         Lab.h
 * Description:  Class definition for class Lab derived from base class GradeItem.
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