/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         Lab.cpp
 * Compilation:  g++ -std=c++11 -Wall src/Lab.cpp -o project
 * Description:  Implementation for class Lab derived from base class GradeItem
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