/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         Exam.cpp
 * Compilation:  g++ -std=c++11 -Wall src/Exam.cpp -o project
 * Description:  Implementation for class Exam derived from base class GradeItem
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

GradeItem* Exam::clone() const {
    return new Exam(*this);
}