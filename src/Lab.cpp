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

Lab::Lab(string name, double score, double maxscore)
    : GradeItem(name, score, maxscore) {
}

double Lab::percent() const {
    return Score / MaxScore * 100.0;
}

GradeItem* Lab::clone() const {
    return new Lab(*this);
}