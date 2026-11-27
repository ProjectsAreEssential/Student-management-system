#include "Student.h"
#include <fstream>
#include <iomanip>
#include <iostream>

// Loads student records from a file
bool loadStudentsFromFile(const std::string& filename,
                         Student roster[][MAX_STUDENTS],
                         int counts[MAX_CLASSES]) {
    std::ifstream inFile(filename);
    if (!inFile.is_open()) {
        return false;
    }

    // Reset class student counts before populating from file
    for (int c = 0; c < MAX_CLASSES; c++) {
        counts[c] = 0;
    }

    int currentClass = 0;
    int id;
    std::string name;
    double grade;

    // Read each "ID Name Grade" row until EOF or class cap is reached
    while (inFile >> id >> name >> grade) {
        if (currentClass >= MAX_CLASSES) {
            break;
        }

        if (counts[currentClass] < MAX_STUDENTS) {
            roster[currentClass][counts[currentClass]] = {id,
                                                          name, 
                                                          grade};
            ++counts[currentClass];
        }

        // Go to the next class row once the current class is full
        if (counts[currentClass] == MAX_STUDENTS) {
            ++currentClass;
        }
    }

    inFile.close();
    return true;
}

// Saves student records to a file
bool saveStudentsToFile(const std::string& filename,
                        const Student roster[][MAX_STUDENTS],
                        const int counts[MAX_CLASSES]) {

    std::ofstream outFile(filename);
    if (!outFile.is_open()) {
        return false;
    }

    for (int c = 0; c < MAX_CLASSES; c++) {
        for (int s = 0; s < counts[c]; s++) {
            outFile << roster[c][s].id << " "
                    << roster[c][s].name << " "
                    << std::fixed << std::setprecision(2)
                    << roster[c][s].grade << "\n";
        }
    }

    outFile.close();
    return true;
}

// Displays every student record grouped by class
void displayAllStudents(const Student roster[][MAX_STUDENTS],
                        const int counts[MAX_CLASSES]) {
    for (int c = 0; c < MAX_CLASSES; c++) {
        std::cout << "\n--- Class " << (c + 1) << " (" 
                  << counts[c] << " students) ---\n"; 
        if (counts[c] == 0) {
            std::cout << " (No students)\n";
            continue;
        }

        for (int s = 0; s < counts[c]; s++) {
            std::cout << "ID: " << roster[c][s].id
                       << " | Name: " << roster[c][s].name
                       << " | Grade: " << std::fixed 
                       << std::setprecision(2)
                       << roster[c][s].grade << "\n";
        }
    }
}

// Finds the student with the highest grade
bool findHighestGrade(const Student roster[][MAX_STUDENTS],
                      const int counts[MAX_CLASSES],
                      Student& highest,
                      int& foundClassIndex) {
    bool found = false; // Tracks whether at least one student exists

    for (int c = 0; c < MAX_CLASSES; c++) {
        for (int s = 0; s < counts[c]; s++) {
            if (!found || roster[c][s].grade > highest.grade) {
                highest = roster[c][s];
                foundClassIndex = c;
                found = true;
            }
        }
    }

    return found;
}

// Finds the student with the lowest grade
bool findLowestGrade(const Student roster[][MAX_STUDENTS],
                     const int counts[MAX_CLASSES],
                     Student& lowest,
                     int& foundClassIndex) {
    bool found = false; // Tracks whether at least one student exists

    for (int c = 0; c < MAX_CLASSES; c++) {
        for (int s = 0; s < counts[c]; s++) {
            if (!found || roster[c][s].grade < lowest.grade) {
                lowest = roster[c][s];
                foundClassIndex = c;
                found = true;
            }
        }
    }

    return found;
}

// Updates the grade of a student across all classes
bool modifyStudentGrade(Student roster[][MAX_STUDENTS],
                         const int counts[MAX_CLASSES],
                         int targetId,
                         double newGrade) {
    for (int c = 0; c < MAX_CLASSES; c++) {
        for (int s = 0; s < counts[c]; s++) {
            if (roster[c][s].id == targetId) {
                roster[c][s].grade = newGrade;
                return true;
            }
        }
    }

    return false; // No student with targetId found
}