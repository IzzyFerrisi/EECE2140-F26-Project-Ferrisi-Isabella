/*
 * Author:       Isabella Ferrisi
 * Course:       EECE 2140 - Computing Fundamentals for Engineers
 * Semester:     Fall 2026
 * Assignment:   Course Project - GradeBook Calculator
 * File:         GradeItem.cpp
 * Description:  Implementation of GradeItem class. Base class for all grade items. stores name, score, max score, and declares 
 *               the virtual percent() and clone(). Defines operator<< for printing.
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