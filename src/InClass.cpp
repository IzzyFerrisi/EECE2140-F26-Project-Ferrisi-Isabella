/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         InClass.cpp
 * Compilation:  g++ -std=c++11 -Wall src/InClass.cpp -o project
 * Description:  Implementation for class InClass derived from base class GradeItem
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
