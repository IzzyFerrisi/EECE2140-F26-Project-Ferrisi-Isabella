/*
 * Author:       Isabella Ferrisi
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - GradeBook Calculator
 * File:         Homework.cpp
 * Description:  Implementation of class Homework derived from base class GradeItem. Calculates Homework grades and 
 *               will deduct 10 points for late submissions.
*/

#include "Homework.h"

const double LateWork = 10.0; // 10 points off for late Homework

Homework::Homework(string name, double score, double maxscore, bool late) // constructor
    : GradeItem(name, score, maxscore), late(late) { // initialize the member variables
}

double Homework::percent() const { // calculate the percentage for the homework assignment
    double p = Score / MaxScore * 100.0; 
    if (late) { // if the homework is turned in late the percentage will be reduced
        p = p - LateWork;
    }
    if (p < 0.0) { // if the percentage is less than 0 it will be adjusted to be 0
        p = 0.0;
    }
    return p;
}

GradeItem* Homework::clone() const { // create a copy of the Homework object
    return new Homework(*this); // return a pointer to the new Homework object
}