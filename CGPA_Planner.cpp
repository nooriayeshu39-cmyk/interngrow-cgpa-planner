#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ---------- Course Structure ----------
struct Course {
    string name;
    string grade;
    float creditHours;
};

// ---------- Function: Convert Grade Letter to GPA Points ----------
float gradeToPoints(string grade) {
    if (grade == "A")  return 4.0;
    if (grade == "A-") return 3.7;
    if (grade == "B+") return 3.3;
    if (grade == "B")  return 3.0;
    if (grade == "B-") return 2.7;
    if (grade == "C+") return 2.3;
    if (grade == "C")  return 2.0;
    if (grade == "C-") return 1.7;
    if (grade == "D")  return 1.0;
    if (grade == "F")  return 0.0;
    return -1; // invalid grade
}

// ---------- Function: Calculate GPA for one Semester ----------
float calculateGPA(vector<Course> &courses) {
    float totalPoints = 0, totalCredits = 0;
    for (auto &c : courses) {
        totalPoints += gradeToPoints(c.grade) * c.creditHours;
        totalCredits += c.creditHours;
    }
    if (totalCredits == 0) return 0;
    return totalPoints / totalCredits;
}

// ---------- Function: Take Input for One Semester ----------
float addSemester(vector<float> &creditsPerSemester) {
    int n;
    cout << "\nKitne courses hain is semester mein? ";
    cin >> n;

    vector<Course> courses(n);
    float semesterCredits = 0;

    for (int i = 0; i < n; i++) {
        cout << "\nCourse " << i + 1 << " ka naam: ";
        cin >> courses[i].name;

        cout << "Grade dalein (A, A-, B+, B, B-, C+, C, C-, D, F): ";
        cin >> courses[i].grade;

        // validate grade
        while (gradeToPoints(courses[i].grade) == -1) {
            cout << "Invalid grade! Dobara dalein: ";
            cin >> courses[i].grade;
        }

        cout << "Credit hours dalein: ";
        cin >> courses[i].creditHours;

        semesterCredits += courses[i].creditHours;
    }

    float gpa = calculateGPA(courses);
    creditsPerSemester.push_back(semesterCredits);

    cout << "\n>>> Is semester ka GPA: " << gpa << endl;
    return gpa;
}

// ---------- Function: Calculate Overall CGPA (Weighted by Credits) ----------
float calculateCGPA(vector<float> &semesterGPAs, vector<float> &creditsPerSemester) {
    float totalPoints = 0, totalCredits = 0;
    for (int i = 0; i < semesterGPAs.size(); i++) {
        totalPoints += semesterGPAs[i] * creditsPerSemester[i];
        totalCredits += creditsPerSemester[i];
    }
    if (totalCredits == 0) return 0;
    return totalPoints / totalCredits;
}

// ---------- Upgrade Feature: Predict Required GPA for Target CGPA ----------
void predictRequiredGPA(float currentCGPA, float completedCredits) {
    float targetCGPA, remainingCredits;

    cout << "\nAapka Target CGPA kya hai? ";
    cin >> targetCGPA;

    cout << "Baaki semesters ke total estimated credit hours kitne hain? ";
    cin >> remainingCredits;

    if (remainingCredits <= 0) {
        cout << "Remaining credit hours 0 se zyada hone chahiye!\n";
        return;
    }

    float totalCredits = completedCredits + remainingCredits;
    float requiredGPA = ((targetCGPA * totalCredits) - (currentCGPA * completedCredits)) / remainingCredits;

    cout << "\n--- Prediction Result ---\n";
    if (requiredGPA > 4.0) {
        cout << "Ye target is scale mein mumkin nahi (Required GPA > 4.0 aa raha hai: "
             << requiredGPA << ")\n";
    } else if (requiredGPA < 0) {
        cout << "Aap already apne target se aage hain! Required GPA: " << requiredGPA << "\n";
    } else {
        cout << "Target CGPA (" << targetCGPA << ") tak pohanchne ke liye,\n";
        cout << "baaki semesters mein average GPA kam se kam: " << requiredGPA << " chahiye.\n";
    }
}

// ---------- Main Menu ----------
int main() {
    vector<float> semesterGPAs;
    vector<float> creditsPerSemester;
    int choice;

    cout << "===== Automated Semester CGPA Planner =====\n";

    do {
        cout << "\n----------- MENU -----------\n";
        cout << "1. Naya Semester Add Karein\n";
        cout << "2. Overall CGPA Dekhein\n";
        cout << "3. Target CGPA ke liye Required GPA Predict Karein\n";
        cout << "4. Exit\n";
        cout << "Choice dalein: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                float gpa = addSemester(creditsPerSemester);
                semesterGPAs.push_back(gpa);
                break;
            }
            case 2: {
                if (semesterGPAs.empty()) {
                    cout << "\nAbhi tak koi semester add nahi hua!\n";
                } else {
                    float cgpa = calculateCGPA(semesterGPAs, creditsPerSemester);
                    cout << "\n>>> Overall CGPA: " << cgpa << endl;
                    for (int i = 0; i < semesterGPAs.size(); i++) {
                        cout << "Semester " << i + 1 << " GPA: " << semesterGPAs[i] << endl;
                    }
                }
                break;
            }
            case 3: {
                if (semesterGPAs.empty()) {
                    cout << "\nPehle kam se kam ek semester add karein!\n";
                } else {
                    float currentCGPA = calculateCGPA(semesterGPAs, creditsPerSemester);
                    float completedCredits = 0;
                    for (float c : creditsPerSemester) completedCredits += c;
                    predictRequiredGPA(currentCGPA, completedCredits);
                }
                break;
            }
            case 4:
                cout << "\nProgram band ho raha hai. Allah Hafiz!\n";
                break;
            default:
                cout << "\nGhalat choice! Dobara koshish karein.\n";
        }

    } while (choice != 4);

    return 0;
}
