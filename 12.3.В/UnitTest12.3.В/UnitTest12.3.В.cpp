#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstring>

#define UNIT_TEST
#include "D:/VS projects/12.3.В/12.3.В.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab123B
{
	TEST_CLASS(UnitTestLab123B)
	{
	public:

		TEST_METHOD(TestBinarySearchStudent)
		{
			const string dataFile = "test_students_12_3.bin";
			const string indexFile = "test_students_12_3.bin.idx";

			{
				ofstream fout(dataFile, ios::binary);
				Assert::IsTrue(fout.is_open());

				Student s1;
				memset(&s1, 0, sizeof(Student));
				strcpy_s(s1.surname, "Шевченко");
				s1.course = 3;
				s1.specialty = COMPUTER_SCIENCE;
				s1.physics = 5;
				s1.math = 5;
				s1.third.programming = 5;

				Student s2;
				memset(&s2, 0, sizeof(Student));
				strcpy_s(s2.surname, "Бондаренко");
				s2.course = 1;
				s2.specialty = INFORMATICS;
				s2.physics = 4;
				s2.math = 4;
				s2.third.numericalMethods = 5;

				Student s3;
				memset(&s3, 0, sizeof(Student));
				strcpy_s(s3.surname, "Коваленко");
				s3.course = 2;
				s3.specialty = LABOR_TRAINING;
				s3.physics = 4;
				s3.math = 3;
				s3.third.pedagogy = 4;

				fout.write((char*)&s1, sizeof(Student));
				fout.write((char*)&s2, sizeof(Student));
				fout.write((char*)&s3, sizeof(Student));
				fout.close();
			}

			Assert::IsTrue(BuildIndexFile(dataFile, indexFile));

			int foundResult = BinarySearchStudent(dataFile, indexFile, "Коваленко", 2, LABOR_TRAINING);
			Assert::AreEqual(1, foundResult);

			int notFoundResult = BinarySearchStudent(dataFile, indexFile, "Мельник", 2, LABOR_TRAINING);
			Assert::AreEqual(0, notFoundResult);

			remove(dataFile.c_str());
			remove(indexFile.c_str());
		}
	};
}