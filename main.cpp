#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

struct Student {
    string name;
    int studentID;
    int *testScores; 
    double scoreAverage; 
    char grade;    
};

Student* getData(int &studentCnt, int &testsCnt);

void calcAverage(Student students[], int studentCnt, int testsCnt);

char calculateLetterGrade(double average);

void printReport(const Student students[], int studentCnt);

void cleanupMemory(Student *students, int studentCnt);


int main() {
    Student *studentData = nullptr; 
    int studentCount = 0;
    int testCount = 0;

    cout << "--- Dynamic Course Grade Processor ---\n";

    studentData = getData(studentCount, testCount);

    if (studentData == nullptr || studentCount == 0) {
        cerr << "Program terminated: Could not read data or memory allocation failed.\n";
        return 1;
    }

    calcAverage(studentData, studentCount, testCount);

    printReport(studentData, studentCount);

    cleanupMemory(studentData, studentCount);

    cout << "\nAll dynamic memory successfully deallocated. Program finished.\n";

    return 0;
}

Student* getData(int &studentCnt, int &testsCnt) {
  
    studentCnt = 10;
    testsCnt = 5;

    string names[] = {"Johnson", "Arlington", "Cooper", "Gupta", "Blair", "Clark", "Kennedy", "Bronson", "Sunny", "Smith"};
    int ids[] = {2528, 2755, 3224, 2730, 3478, 3994, 2209, 3500, 2939, 2548};
    int scores[][5] = {
        {85, 83, 77, 91, 75},
        {80, 90, 95, 93, 46},
        {78, 81, 11, 90, 73},
        {92, 83, 30, 69, 87},
        {23, 45, 50, 38, 39},
        {66, 75, 45, 89, 67},
        {77, 31, 52, 74, 83},
        {93, 94, 89, 77, 97},
        {79, 85, 29, 93, 82},
        {85, 72, 49, 75, 63}
    };
  
    Student *students = new (nothrow) Student[studentCnt];
    if (students == nullptr) {
        return nullptr; 
    }

    for (int i = 0; i < studentCnt; ++i) {
        students[i].name = names[i];
        students[i].studentID = ids[i];
        students[i].testScores = new (nothrow) int[testsCnt];
        if (students[i].testScores == nullptr) {
            
        }

        for (int j = 0; j < testsCnt; ++j) {
            students[i].testScores[j] = scores[i][j];
        }
    }

    return students;
}

void calcAverage(Student students[], int studentCnt, int testsCnt) {
    for (int i = 0; i < studentCnt; ++i) {
        int sum = 0;
        for (int j = 0; j < testsCnt; ++j) {
            sum += students[i].testScores[j];
        }

        students[i].scoreAverage = static_cast<double>(sum) / testsCnt;
        students[i].grade = calculateLetterGrade(students[i].scoreAverage);
    }
}

char calculateLetterGrade(double average) {

    if (average >= 90) {
        return 'A';
    } else if (average >= 80) {
        return 'B';
    } else if (average >= 70) {
        return 'C';
    } else if (average >= 60) {
        return 'D';
    } else {
        return 'F';
    }
}

void printReport(const Student students[], int studentCnt) {
    
    const int NAME_WIDTH = 12;
    const int ID_WIDTH = 6;
    const int AVG_WIDTH = 8;
    const int GRADE_WIDTH = 6;

    cout << fixed << setprecision(1);

    
    cout << "\n======================================================\n";
    cout << "               Final Course Grade Report\n";
    cout << "======================================================\n";
    cout << setw(NAME_WIDTH) << left << "Student" 
         << setw(ID_WIDTH) << left << "ID"
         << setw(AVG_WIDTH) << right << "Score" 
         << setw(GRADE_WIDTH) << right << "Grade" << endl;
    cout << "------------------------------------------------------\n";

  
    for (int i = 0; i < studentCnt; ++i) {
        cout << setw(NAME_WIDTH) << left << students[i].name 
             << setw(ID_WIDTH) << left << students[i].studentID
             << setw(AVG_WIDTH) << right << students[i].scoreAverage
             << setw(GRADE_WIDTH) << right << students[i].grade << endl;
    }
    cout << "======================================================\n";
}

void cleanupMemory(Student *students, int studentCnt) {
    if (students == nullptr) return;

    
    for (int i = 0; i < studentCnt; ++i) {
        if (students[i].testScores != nullptr) {
            delete[] students[i].testScores;
            students[i].testScores = nullptr;
        }
    }

    delete[] students;

}