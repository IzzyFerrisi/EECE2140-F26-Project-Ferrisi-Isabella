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