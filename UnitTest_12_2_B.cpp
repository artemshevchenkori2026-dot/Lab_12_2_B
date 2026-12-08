#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>
#include <cstring>

#define UNIT_TEST
#include "../Lab_12_2_B/Lab_12_2_B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestLab122B
{
    TEST_CLASS(UnitTestLab122B)
    {
    public:
        TEST_METHOD(TestCountGradesAndExcellentStudents)
        {
            const string testFile = "test_students_12_2.bin";

            Student s1{};
            strcpy_s(s1.surname, "Petrenko");
            s1.course = 2;
            s1.spec = CS;
            s1.physics = 5;
            s1.math = 5;
            s1.third.programming = 5;

            Student s2{};
            strcpy_s(s2.surname, "Kovalenko");
            s2.course = 3;
            s2.spec = INF;
            s2.physics = 4;
            s2.math = 5;
            s2.third.numericalMethods = 5;

            Student s3{};
            strcpy_s(s3.surname, "Shevchenko");
            s3.course = 1;
            s3.spec = ME;
            s3.physics = 5;
            s3.math = 5;
            s3.third.pedagogy = 4;

            {
                ofstream fout(testFile, ios::binary);
                fout.write(reinterpret_cast<const char*>(&s1), sizeof(Student));
                fout.write(reinterpret_cast<const char*>(&s2), sizeof(Student));
                fout.write(reinterpret_cast<const char*>(&s3), sizeof(Student));
            }

            // тестування 1 функції
            int phys5 = 0, math5 = 0, prog5 = 0, num5 = 0, ped5 = 0;
            bool ok = CountExcellentBySubject(testFile, phys5, math5, prog5, num5, ped5);

            Assert::IsTrue(ok);
            Assert::AreEqual(2, phys5);
            Assert::AreEqual(3, math5);
            Assert::AreEqual(1, prog5); 
            Assert::AreEqual(1, num5);
            Assert::AreEqual(0, ped5);

            // тестування 2 функції
            int both5 = CountPhysicsAndMathExcellent(testFile);
            Assert::AreEqual(2, both5);

            remove(testFile.c_str());
        }
    };
}