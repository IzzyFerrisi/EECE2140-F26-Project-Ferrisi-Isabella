/*
 * Author:       Isabella Ferrisi
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - GradeBook Calculator
 * File:         Exam.cpp
 * Description:  Implementation for class Exam derived from base class GradeItem. Calculates Exam grades and 
 *               will add 5 bonus points to exam if a student gets the bonus question correct.
*/

#include "Exam.h"

const double Exam_Bonus = 5.0; // +5 bonus points when student gets bonus question correct

Exam::Exam(string name, double score, double maxscore, bool bonus)
    : GradeItem(name, score, maxscore), hasBonus(bonus) {
}

double Exam::percent() const {
    double p = Score / MaxScore * 100.0; // percentage calculated by score / max score
    if (hasBonus) {
        p = p + Exam_Bonus; // if student got bonus question correct, add bonus points
    }
    return p;
}

GradeItem* Exam::clone() const { // create a copy of the Exam object
    return new Exam(*this); // return a pointer to the new Exam object
}