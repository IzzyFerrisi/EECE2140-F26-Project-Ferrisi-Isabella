/*
 * Full Name:    Isabella Ferrisi
 * Student ID:   002077163
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Section:      05
 * Semester:     Fall 2026
 * Assignment:   Course Project - Gradebook Calculator
 * File:         GradeItem.cpp
 * Compilation:  g++ -std=c++11 -Wall src/GradeItem.cpp -o project
 * Description:  Implementation of gradeitem class
*/

#include "GradeItem.h"

GradeItem::GradeItem(string name, double score, double maxscore)
    : Name(name), Score(score), MaxScore(maxscore) {
}

GradeItem::~GradeItem() {
}

string GradeItem::getName() const {
    return Name;
}

double GradeItem::getScore() const {
    return Score;
}

double GradeItem::getMaxScore() const {
    return MaxScore;
}

ostream& operator<<(ostream& os, const GradeItem& item) {
    os << item.Name << ": " << item.Score << "/" << item.MaxScore << " (" << item.percent() << "%)";
    return os;
}