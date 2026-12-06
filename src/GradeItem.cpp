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

GradeItem::GradeItem(string name, double score, double maxscore) // constructor
    : Name(name), Score(score), MaxScore(maxscore) { // initialize the member variables
}

GradeItem::~GradeItem() { // destructor
}

string GradeItem::getName() const { // get the name of the grade item
    return Name;
}

double GradeItem::getScore() const { // get the score of the grade item
    return Score;
}

double GradeItem::getMaxScore() const { // get the maximum score of the grade item
    return MaxScore;
}

ostream& operator<<(ostream& os, const GradeItem& item) { // overload the << operator for printing
    os << item.Name << ": " << item.Score << "/" << item.MaxScore << " (" << item.percent() << "%)"; // print the grade item information
    return os;
}