/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         Homework.cpp
 * Compilation:  g++ -std=c++11 -Wall src/Homework.cpp -o project
 * Description:  Implementation of class Homework derived from base class GradeItem
*/

#include "Homework.h"

const double LateWork = 10.0; // 10 points off for late Homework

Homework::Homework(string name, double score, double maxscore, bool late)
    : GradeItem(name, score, maxscore), late(late) {
}

double Homework::percent() const {
    double p = Score / MaxScore * 100.0;
    if (late) {
        p = p - LateWork;
    }
    if (p < 0.0) {
        p = 0.0;
    }
    return p;
}

GradeItem* Homework::clone() const {
    return new Homework(*this);
}