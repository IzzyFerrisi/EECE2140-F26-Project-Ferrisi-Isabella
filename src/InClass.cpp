/*
 * Author:       Isabella Ferrisi
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - GradeBook Calculator
 * File:         InClass.cpp
 * Description:  Implementation for class InClass derived from base class GradeItem. Calculates InClass activity grades and 
 *               will give a 0% if the student was not present in class for the activity.
*/

#include "InClass.h"

InClass::InClass(string name, double score, double maxscore, bool present)
    : GradeItem(name, score, maxscore), wasPresent(present) {
}

double InClass::percent() const {
    if (!wasPresent) {
        return 0.0;
    }
    return Score / MaxScore * 100.0;
}

GradeItem* InClass::clone() const {
    return new InClass(*this);
}
