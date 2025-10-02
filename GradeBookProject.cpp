
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;


const int MAX_STUDENTS = 100;    
const int NUM_TESTS = 5;          


int readData(ifstream& inFile, string names[], int scores[][NUM_TESTS]);

void calculateAverages(int scores[][NUM_TESTS], double averages[], int count);

char getLetterGrade(double avg);

void printReport(string names[], double averages[], int count);


int main() {

    string names[MAX_STUDENTS];
    int scores[MAX_STUDENTS][NUM_TESTS];
    double averages[MAX_STUDENTS];


    ifstream inFile("StudentGrades.txt");
    if (!inFile) {
        cout << "Error opening file.\n";
        return 1;
    }


    int studentCount = readData(inFile, names, scores);


    calculateAverages(scores, averages, studentCount);


    printReport(names, averages, studentCount);

    return 0;
}

int readData(ifstream& inFile, string names[], int scores[][NUM_TESTS]) {
    int count = 0;
    while (count < MAX_STUDENTS && inFile >> names[count]) {
        for (int j = 0; j < NUM_TESTS; j++) {
            inFile >> scores[count][j];
        }
        count++;
    }
    return count;
}

void calculateAverages(int scores[][NUM_TESTS], double averages[], int count) {
    for (int i = 0; i < count; i++) {
        int sum = 0;
        for (int j = 0; j < NUM_TESTS; j++) {
            sum += scores[i][j];
        }
        averages[i] = static_cast<double>(sum) / NUM_TESTS;
    }
}

char getLetterGrade(double avg) {
    if (avg >= 90) return 'A';
    else if (avg >= 80) return 'B';
    else if (avg >= 70) return 'C';
    else if (avg >= 60) return 'D';
    else return 'F';
}

void printReport(string names[], double averages[], int count) {
    cout << left << setw(15) << "Name"
        << setw(10) << "Average"
        << setw(6) << "Grade" << endl;
    cout << "---------------------------------\n";

    for (int i = 0; i < count; i++) {
        cout << left << setw(15) << names[i]
            << setw(10) << fixed << setprecision(2) << averages[i]
            << setw(6) << getLetterGrade(averages[i]) << endl;
    }
}