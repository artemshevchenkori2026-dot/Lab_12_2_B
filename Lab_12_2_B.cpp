#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>
#include <limits>

//students.bin 4
//Petrenko 20555
//Kovalenko 31455
//Shevchenko 12554
//Bondar 20545

using namespace std;

enum Specialty {
    CS = 0,
    INF,
    ME,
    PI,
    LT
};

union ThirdGrade {
    int programming;
    int numericalMethods;
    int pedagogy;
};

struct Student {
    char surname[40];
    int course;
    Specialty spec;
    int physics;
    int math;
    ThirdGrade third;
};

void ClearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int InputInt(const string& prompt, int minV, int maxV) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minV && val <= maxV) {
            ClearInput();
            return val;
        }
        cout << "Invalid input! Enter an integer from " << minV << " to " << maxV << ".\n";
        ClearInput();
    }
}

string SpecialtyToString(Specialty s) {
    switch (s) {
    case CS:  return "Comp. Science";
    case INF: return "Informatics";
    case ME:  return "Math & Econ.";
    case PI:  return "Phys. & Inf.";
    case LT:  return "Labor Train.";
    default:  return "Unknown";
    }
}
// створення бінарного файлу зі структурами Student
void CreateStudentsFile(const string& filename) {
    ofstream fout(filename, ios::binary);
    if (!fout.is_open()) {
        cerr << "Error: Cannot create file.\n";
        return;
    }

    int n = InputInt("Enter number of students: ", 1, 1000);
    for (int i = 0; i < n; ++i) {
        Student st{};
        cout << "\nStudent #" << (i + 1) << ":\n";
        cout << "Surname: ";
        cin.getline(st.surname, sizeof(st.surname));
        st.course = InputInt("Course (1-6): ", 1, 6);

        cout << "Specialty (0 - Comp. Science, 1 - Informatics, 2 - Math & Econ., 3 - Phys. & Inf., 4 - Labor Train.):\n";
        st.spec = static_cast<Specialty>(InputInt("Choice (0-4): ", 0, 4));

        st.physics = InputInt("Physics grade (2-5): ", 2, 5);
        st.math = InputInt("Math grade (2-5): ", 2, 5);

        if (st.spec == CS) {
            st.third.programming = InputInt("Programming grade (2-5): ", 2, 5);
        }
        else if (st.spec == INF) {
            st.third.numericalMethods = InputInt("Numerical Methods grade (2-5): ", 2, 5);
        }
        else {
            st.third.pedagogy = InputInt("Pedagogy grade (2-5): ", 2, 5);
        }

        fout.write(reinterpret_cast<const char*>(&st), sizeof(Student));
    }
}
// виведення даних із бінарного файлу на екран у вигляді 9-стовпцевої таблиці
void PrintStudentsTable(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin.is_open()) {
        cerr << "Error: Cannot open file.\n";
        return;
    }

    cout << "\n=========================================================================================================\n";
    cout << "                                     STUDENTS PERFORMANCE TABLE (LEVEL B)                                \n";
    cout << "=========================================================================================================\n";
    cout << "| No | Surname              | Crs  | Specialty      | Phys | Math | Progr. | Num.Meth | Pedag. |\n";
    cout << "---------------------------------------------------------------------------------------------------------\n";

    Student st;
    int idx = 0;
    while (fin.read(reinterpret_cast<char*>(&st), sizeof(Student))) {
        cout << "| " << setw(2) << right << ++idx << " | "
            << setw(20) << left << st.surname << " | "
            << setw(4) << right << st.course << " | "
            << setw(14) << left << SpecialtyToString(st.spec) << " | "
            << setw(4) << right << st.physics << " | "
            << setw(4) << right << st.math << " | ";

        if (st.spec == CS) {
            cout << setw(6) << right << st.third.programming << " | "
                << setw(8) << right << "-" << " | "
                << setw(6) << right << "-" << " |\n";
        }
        else if (st.spec == INF) {
            cout << setw(6) << right << "-" << " | "
                << setw(8) << right << st.third.numericalMethods << " | "
                << setw(6) << right << "-" << " |\n";
        }
        else {
            cout << setw(6) << right << "-" << " | "
                << setw(8) << right << "-" << " | "
                << setw(6) << right << st.third.pedagogy << " |\n";
        }
    }
    cout << "=========================================================================================================\n";
}

// пошук у файлі та підрахунок кількості оцінок 5 по кожному з 5 предметів окремо
bool CountExcellentBySubject(const string& filename, int& phys5, int& math5, int& prog5, int& num5, int& ped5) {
    ifstream fin(filename, ios::binary);
    if (!fin.is_open()) return false;

    phys5 = math5 = prog5 = num5 = ped5 = 0;
    Student st;
    while (fin.read(reinterpret_cast<char*>(&st), sizeof(Student))) {
        if (st.physics == 5) phys5++;
        if (st.math == 5) math5++;
        if (st.spec == CS && st.third.programming == 5) prog5++;
        else if (st.spec == INF && st.third.numericalMethods == 5) num5++;
        else if (st.spec != CS && st.spec != INF && st.third.pedagogy == 5) ped5++;
    }
    return true;
}

// пошук у файлі та підрахунок кількості студентів які отримали 5 і з фізики і з математики
int CountPhysicsAndMathExcellent(const string& filename) {
    ifstream fin(filename, ios::binary);
    if (!fin.is_open()) return -1;

    int count = 0;
    Student st;
    while (fin.read(reinterpret_cast<char*>(&st), sizeof(Student))) {
        if (st.physics == 5 && st.math == 5) {
            count++;
        }
    }
    return count;
}

#ifndef UNIT_TEST
int main() {
    string filename;
    cout << "Enter binary file name: ";
    getline(cin, filename);

    CreateStudentsFile(filename);
    PrintStudentsTable(filename);

    int phys5, math5, prog5, num5, ped5;
    if (CountExcellentBySubject(filename, phys5, math5, prog5, num5, ped5)) {
        cout << "\nCount of '5' grades by subject:\n"
            << " - Physics: " << phys5 << "\n"
            << " - Math: " << math5 << "\n"
            << " - Programming: " << prog5 << "\n"
            << " - Numerical Methods: " << num5 << "\n"
            << " - Pedagogy: " << ped5 << "\n";
    }

    int both5 = CountPhysicsAndMathExcellent(filename);
    if (both5 >= 0) {
        cout << "Students with '5' in both Physics and Math: " << both5 << "\n";
    }

    return 0;
}
#endif