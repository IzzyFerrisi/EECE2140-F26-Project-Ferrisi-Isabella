/*
 * Author:       Isabella Ferrisi
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - GradeBook Calculator
 * File:         Lab.cpp
 * Description:  Implementation for class Lab derived from base class GradeItem. Calculates Lab grades by dividing the score 
 *               by the max score.
*/

#include "Lab.h"

Lab::Lab(string name, double score, double maxscore) // constructor
    : GradeItem(name, score, maxscore) { // initialize the member variables
}

double Lab::percent() const { // calculate the percentage for the lab assignment
    return Score / MaxScore * 100.0;
}

GradeItem* Lab::clone() const { // create a copy of the Lab object
    return new Lab(*this); // return a pointer to the new Lab object
}