#include "Student.h"
#include <iomanip>
#include <iostream>
#include <string>

int main() {
    const std::string filename = "students.txt";
    Student roster[MAX_CLASSES][MAX_STUDENTS];
    int counts[MAX_CLASSES] = {0};

    if (!loadStudentsFromFile(filename, roster, counts)) {
        std::cerr << "Error: Could not open " << filename
                  << " for reading.\n";
        return 1;
    }

    std::cout << "Loaded students record from " << filename << ".\n";
    displayAllStudents(roster, counts);

    // Search for and display initial highest and lowest grades.
    Student highest{};
    Student lowest{};
    int highClass = -1;
    int lowClass = -1;

    bool hasHigh = findHighestGrade(roster, counts, highest, highClass);
    bool hasLow = findLowestGrade(roster, counts, lowest, lowClass);

    std::cout << "\n--- Initial Grade Summary ---\n";
    if (hasHigh && hasLow) {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Highest Grade: " << highest.grade
                  << " (" << highest.name << ", ID " << highest.id
                  << ", Class " << (highClass + 1) << ")\n";
        std::cout << "Lowest Grade:  " << lowest.grade
                  << " (" << lowest.name << ", ID " << lowest.id
                  << ", Class " << (lowClass + 1) << ")\n";
    } else {
        std::cout << "No student records found.\n";
    }

    // Prompt user to modify student grades by ID
    char choice = 'n';
    std::cout << "\nModify a student's grade? (y/n): ";
    std::cin >> choice;

    while (choice == 'y' || choice == 'Y') {
        int targetId;
        double newGrade;

        std::cout << "Enter student ID: ";
        std::cin >> targetId;
        std::cout << "Enter new grade: ";
        std::cin >> newGrade;

        if (modifyStudentGrade(roster, counts, targetId, newGrade)) {
            std::cout << "Grade updated.\n";
        } else {
            std::cout << "No student found with ID " << targetId << ".\n";
        }

        std::cout << "Modify another grade? (y/n): ";
        std::cin >> choice;
    }

    // Re-check highest and lowest grades after any modifications
    hasHigh = findHighestGrade(roster, counts, highest, highClass);
    hasLow = findLowestGrade(roster, counts, lowest, lowClass);

    std::cout << "\n--- Updated Grade Summary ---\n";
    if (hasHigh && hasLow) {
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Highest Grade: " << highest.grade
                  << " (" << highest.name << ", ID " << highest.id
                  << ", Class " << (highClass + 1) << ")\n";
        std::cout << "Lowest Grade:  " << lowest.grade
                  << " (" << lowest.name << ", ID " << lowest.id
                  << ", Class " << (lowClass + 1) << ")\n";
    } else {
        std::cout << "No student records found.\n";
    }

    // Save updated records back to students.txt
    if (!saveStudentsToFile(filename, roster, counts)) {
        std::cerr << "Error: Could not save changes to '" << filename << "'.\n";
        return 1;
    }

    std::cout << "\nSaved updated records to '" << filename << "'.\n";
    return 0;
}