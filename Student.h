#ifndef STUDENT_H
#define STUDENT_H

#include <string>

// Max number of classes and students per class
const int MAX_CLASSES = 4;
const int MAX_STUDENTS = 15;

// Groups a student's id, name and grade
struct Student {
    int id;
    std::string name;
    double grade;
};

// Loads student records from a file
bool loadStudentsFromFile(const std::string& filename,
                         Student roster[][MAX_STUDENTS],
                         int counts[MAX_CLASSES]);

// Saves student records to a file
bool saveStudentsToFile(const std::string& filename,
                        const Student roster[][MAX_STUDENTS],
                        const int counts[MAX_CLASSES]);

// Displays every student record grouped by class
void displayAllStudents(const Student roster[][MAX_STUDENTS],
                        const int counts[MAX_CLASSES]);

// Finds the student with the highest grade
bool findHighestGrade(const Student roster[][MAX_STUDENTS],
                      const int counts[MAX_CLASSES],
                      Student& highest,
                      int& foundClassIndex);

// Finds the student with the lowest grade
bool findLowestGrade(const Student roster[][MAX_STUDENTS],
                     const int counts[MAX_CLASSES],
                     Student& lowest,
                     int& foundClassIndex);

// Updates the grade of a student across all classes
bool modifyStudentGrade(Student roster[][MAX_STUDENTS],
                         const int counts[MAX_CLASSES],
                         int targetId,
                         double newGrade);
#endif // STUDENT_H