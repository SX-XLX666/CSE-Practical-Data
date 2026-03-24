#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>

using namespace std;

class Course {
public:
    string courseName;
    string courseCode;
    int credits;
    int enrolled;

    void display() {
        cout << "-----------------------------------" << endl;
        cout << "Course: " << courseName << " (" << courseCode << ")" << endl;
        cout << "Credits: " << credits << " | Students: " << enrolled << endl;
    }
};

int main() {
    // Open the file created in your workspace
    ifstream file("courses.csv");
    
    if (!file.is_open()) {
        cout << "Error: 'courses.csv' file not found!" << endl;
        return 1;
    }

    Course courses[20]; 
    int count = 0;
    string line, header;

    // Skip the header row
    getline(file, header);

    // Read the file line by line
    while (count < 20 && getline(file, line)) {
        if (line.empty()) continue; 

        stringstream ss(line);
        string tempCred, tempEnrolled;

        // Parsing CSV columns based on your file structure
        getline(ss, courses[count].courseName, ',');
        getline(ss, courses[count].courseCode, ',');
        getline(ss, tempCred, ',');
        getline(ss, tempEnrolled, ',');

        if (!tempCred.empty() && !tempEnrolled.empty()) {
            try {
                courses[count].credits = stoi(tempCred);
                courses[count].enrolled = stoi(tempEnrolled);
                count++;
            } catch (...) {
                continue; 
            }
        }
    }
    file.close();

    // 1. Comparison logic to find the course with highest enrollment
    if (count > 0) {
        int maxIndex = 0;
        for (int i = 1; i < count; i++) {
            if (courses[i].enrolled > courses[maxIndex].enrolled) {
                maxIndex = i;
            }
        }

        cout << "System Status: " << count << " courses successfully loaded." << endl;
        cout << "\n>>> HIGHEST ENROLLMENT IDENTIFIED <<<" << endl;
        courses[maxIndex].display();

        // 2. NEW SEARCH FEATURE
        string searchCode;
        bool found = false;

        cout << "\n===================================" << endl;
        cout << "ENTER COURSE CODE TO SEARCH: ";
        cin >> searchCode;

        for (int i = 0; i < count; i++) {
            // Note: Comparison is case-sensitive (e.g., DS101 != ds101)
            if (courses[i].courseCode == searchCode) {
                cout << "\nMATCH FOUND:" << endl;
                courses[i].display();
                found = true;
                break; // Stop searching once found
            }
        }

        if (!found) {
            cout << "\nError: Course code '" << searchCode << "' not found in database." << endl;
        }

    } else {
        cout << "No valid data processed. Check your courses.csv file." << endl;
    }

    return 0;
}