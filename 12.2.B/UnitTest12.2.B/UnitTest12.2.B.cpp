#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstring>

#define UNIT_TEST
#include "D:/VS projects/12.2.B/12.2.B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab122B
{
	TEST_CLASS(UnitTestLab122B)
	{
	public:

		TEST_METHOD(TestCountStudentsWithoutThrees)
		{
			const string testFile = "test_students_12_2.bin";

			{
				ofstream fout(testFile, ios::binary);
				Assert::IsTrue(fout.is_open());

				Student s1;
				memset(&s1, 0, sizeof(Student));
				strcpy(s1.surname, "Петренко");
				s1.course = 2;
				s1.specialty = COMPUTER_SCIENCE;
				s1.physics = 5;
				s1.math = 4;
				s1.third.programming = 5; // усі >= 4 -> без трійок (підходить)

				Student s2;
				memset(&s2, 0, sizeof(Student));
				strcpy(s2.surname, "Коваленко");
				s2.course = 1;
				s2.specialty = INFORMATICS;
				s2.physics = 4;
				s2.math = 3;                // є трійка -> не підходить
				s2.third.numericalMethods = 5;

				Student s3;
				memset(&s3, 0, sizeof(Student));
				strcpy(s3.surname, "Шевченко");
				s3.course = 3;
				s3.specialty = LABOR_TRAINING;
				s3.physics = 4;
				s3.math = 4;
				s3.third.pedagogy = 4;    // усі >= 4 -> без трійок (підходить)

				fout.write((char*)&s1, sizeof(Student));
				fout.write((char*)&s2, sizeof(Student));
				fout.write((char*)&s3, sizeof(Student));
				fout.close();
			}

			int actualCount = CountStudentsWithoutThrees(testFile);

			Assert::AreEqual(2, actualCount);

			remove(testFile.c_str());
		}
	};
}