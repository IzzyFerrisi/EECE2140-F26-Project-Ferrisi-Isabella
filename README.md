ReadME.md

> **Tip:** This file is written in Markdown. The raw view in the VS Code
> editor will show symbols such as `#`, `|`, and `` ``` `` instead of
> formatted headings, tables, and code blocks. For the formatted view,
> press **Ctrl+Shift+V** (macOS: **Cmd+Shift+V**) to open the rendered
> preview.


# Gradebook Calculator


**EECE 2140 — Computing Fundamentals for Engineers · Fall 2026 · Course Project**


> Replace every item in square brackets, and delete these instruction
> lines (the ones starting with `>`) before your final submission.
> Every heading below is required (Handout Section 3.4).


## 1. Description


Course grades, averages, assignment weight, bonus points, and late penalties are all factors that make a student's understanding of their true academic standing in a class more difficult to understand. Although a course syllabus will specify these details, manually calculating grades can be confusing regardless, not to mention tedious and leaving room for bias and error. This simple program will aim to help students remove stress from such uncertainty. 
To aid this problem, this program creates a Gradebook calculator that will increase the simplicity and ease of understanding student grades. This calculator can read a file of grades for a course that has four categories of grade items: Homework, Labs, In-class activities. Each grade item has a different weight and different added parameters. Homework is weighted at 30% and has an added parameter of a late penalty which will remove 10 points if turned in late. Labs are weighted at 20% and are graded solely on the points earned and maximum possible points earned. In-class activities are weighted at 15% and have an added parameter of if the student was present when the activity was done so that if they were absent the grade will be reduced to a 0. Finally, exams are weighted at 35% with an added parameter of bonus points which will add 5 points to the grade if the student answered the bonus question correctly.
The course grade will be determined by the grade items and then converted into a letter grade between A and F. This information will be written into an output file as a report card which will have the students name in the file name. 


## 2. Team


| Name | Student ID | GitHub username |
| --- | --- | --- |
| Isabella Ferrisi | 002077163 | IzzyFerrisi |


## 3. Build and Run


Build from the repository root (VS Code: **Terminal → Run Build Task**,
or **Ctrl+Shift+B** / **Cmd+Shift+B**):


```bash
g++ -std=c++11 -Wall src/*.cpp -o project
```


Run:


```bash
./project
```


When prompted with the menu, begin by choosing option 1 to load a file such as “docs/Sample.txt” in order to gather more grade information.


## 4. Input File Format


For each input file, each line represent one grade item in the format:
Type Name Score Max-Score Other
**Each variable is separated by a space
**Type: defined by the first letter for the grade item (eg. Homework would be entered at “H”)
**Name: one word with no spaces
**Score and Max-Score: a positive number 
**Other: an added bool variable parameter in Homework, In-class activity, and exam that changes for different grade items (Homework - late penalty; In-class activity - attendance; Exam - bonus)


Files in data/:
data/empty.txt = empty file to test error message for empty file
data/ExampleGrades.txt = file with 19 lines: 16 lines in proper format and 3 blank lines to test error message for invalid lines
data/GoodGrades.txt = file with 20 lines in proper format with very high grades
data/InvalidGrades.txt = file with 10 lines including invalid inputs for every variable
data/Sample.txt = file with 4 lines in proper format to easily hand check calculations


```text
H HW1 80 100 0
L LAB1 40 50
I INCLASS1 5 5 1
E EXAM1 70 100 0
```


## 5. Output


The program prints a menu to prompt the user. Invalid lines within an input file are printed in the command window as “Line x: invalid input  (skipped)”. Menu choice 5 will write a report card to a file with a filename format “docs/<student>_report_card.txt”. This will send the file containing every grade item, average of each grade item, overall course grade, and the letter grade to the docs folder in the repository. 


## 6. Classes


| Class | Base class (if any) | Responsibility | Written by |
| --- | --- | --- | --- |
| GradeItem | — | Base class holding a name, score, and max score; virtual percent() and clone() | Isabella Ferrisi |
| Homework | GradeItem | Computes Homework percentage and subtracts a late penalty | Isabella Ferrisi |
| Lab | GradeItem | Computes Lab percentage | Isabella Ferrisi |
| InClass | GradeItem | Computes In-class activity percentage or gives a 0 if the student was absent | Isabella Ferrisi |
| Exam | GradeItem | Computes Exam percentage and adds bonus points if earned | Isabella Ferrisi |
| GradeBook | — | Loads and validates files, takes the grade items and computes averages, course grade, and letter grade, and writes the report | Isabella Ferrisi |


## 7. Required Features (R1–R8)


| Requirement | File(s) | Function(s) or class(es) |
| --- | --- | --- |
| R1 Classes and encapsulation | All class .h and .cpp files | Six classes, protected and private data, constructors, destructors, copy constructors, and getters |
| R2 Inheritance and polymorphism | GradeItem.h, Homework.cpp, Lab.cpp, InClass.cpp, Exam.cpp, Gradebook.cpp | virtual percent() overridden by derived classes, virtual destructor in GradeItem, GradeBook::GradeAverage() takes percent() from the GradeItem* pointers |
| R3 Dynamic memory (destructor, copy constructor, assignment operator) | GradeBook.cpp, GradeBook.h | GradeBook::addItem() uses new, ~GradeBook() is destructor, copy constructor, operator=, deep copy |
| R4 Operator overloading | GradeItem.cpp, GradeBook.cpp | operator<<, operator[], operator= |
| R5 Strings and vectors | GradeItem.h, GradeBook.h, main.cpp | string used for names, string addition for file name, vector<GradeItem*>, vector<char> |
| R6 File input and output | all .txt files, GradeBook.cpp | loadfile(), appendToFile(), writeReport() |
| R7 Separate compilation | all src/ files | each class has one .h and one .cpp file, short main.cpp |
| R8 Console interface and validation | main.cpp, GradeBook.cpp | menu loop gives choices, addNewItem(), GradeBook::addItem() and loadFile() won't use invalid inputs |


## 8. Elective Features (at least two)


| Elective | File(s) | Function(s) or class(es) |
| --- | --- | --- |
| Abstract Base Class | GradeItem.h | GradeItem had pure virtual percent() and clone() |
| Enum type | GradeBook.h, GradeBook.cpp | enum LetterGrade used in letterGrade() and letter() |


## 9. Extensions


N/A


## 10. Known Limitations

- Grade Item names and student names for file names must be one word with no spaces.
- Grade Item letters must be capital (eg. “H” instead of “h” for Homework)
- Blank lines are reported as invalid lines 
- Must used data/ to type in file name

