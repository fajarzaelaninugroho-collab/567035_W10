#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

const int NUM_STUDENTS = 20;

// Definisi struct studentType
struct studentType {
    string studentFName;
    string studentLName;
    int testScore;
    char grade;
};

// Membaca data mahasiswa dari file
void readStudentData(ifstream& infile, studentType students[], int size) {
    for (int i = 0; i < size; i++) {
        infile >> students[i].studentFName 
               >> students[i].studentLName 
               >> students[i].testScore;
    }
}

// Menentukan grade berdasarkan score
void assignGrades(studentType students[], int size) {
    for (int i = 0; i < size; i++) {
        if (students[i].testScore >= 90)
            students[i].grade = 'A';
        else if (students[i].testScore >= 80)
            students[i].grade = 'B';
        else if (students[i].testScore >= 70)
            students[i].grade = 'C';
        else if (students[i].testScore >= 60)
            students[i].grade = 'D';
        else
            students[i].grade = 'F';
    }
}

// Mencari score tertinggi
int findHighestScore(const studentType students[], int size) {
    int maxScore = students[0].testScore;
    
    for (int i = 1; i < size; i++) {
        if (students[i].testScore > maxScore) {
            maxScore = students[i].testScore;
        }
    }
    
    return maxScore;
}

// Mencetak semua data mahasiswa
void printAllStudents(ofstream& outfile, const studentType students[], int size) {
    outfile << "Student Name" << setw(25) << " " 
            << "Test Score" << setw(5) << " " 
            << "Grade" << endl;
    outfile << string(60, '-') << endl;
    
    for (int i = 0; i < size; i++) {
        string fullName = students[i].studentLName + ", " + students[i].studentFName;
        outfile << left << setw(30) << fullName
                << right << setw(10) << students[i].testScore
                << setw(10) << students[i].grade << endl;
    }
}

// Mencetak nama mahasiswa dengan score tertinggi
void printStudentsWithHighestScore(ofstream& outfile, 
                                   const studentType students[], 
                                   int size, 
                                   int highestScore) {
    outfile << "\nStudents with the highest test score:\n";
    
    for (int i = 0; i < size; i++) {
        if (students[i].testScore == highestScore) {
            outfile << left << setw(15) << students[i].studentLName + ", " 
                    << students[i].studentFName << endl;
        }
    }
    
    outfile << "\nHighest Test Score: " << highestScore << endl;
}

int main() {
    ifstream infile;
    ofstream outfile;
    string inputFileName;
    string outputFileName;
    studentType students[NUM_STUDENTS];
    int highestScore;
    
    // Input nama file
    cout << "Enter input file name: ";
    cin >> inputFileName;
    
    cout << "Enter output file name: ";
    cin >> outputFileName;
    
    // Buka file input
    infile.open(inputFileName.c_str());
    if (!infile) {
        cout << "Cannot open input file: " << inputFileName << endl;
        return 1;
    }
    
    // Buka file output
    outfile.open(outputFileName.c_str());
    if (!outfile) {
        cout << "Cannot open output file: " << outputFileName << endl;
        return 1;
    }
    
    // Panggil fungsi-fungsi
    readStudentData(infile, students, NUM_STUDENTS);
    assignGrades(students, NUM_STUDENTS);
    highestScore = findHighestScore(students, NUM_STUDENTS);
    printAllStudents(outfile, students, NUM_STUDENTS);
    printStudentsWithHighestScore(outfile, students, NUM_STUDENTS, highestScore);
    
    // Tutup file
    infile.close();
    outfile.close();
    
    cout << "\nData has been processed successfully!" << endl;
    cout << "Check " << outputFileName << " for results." << endl;
    
    return 0;
}