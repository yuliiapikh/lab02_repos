#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <string>
#include "D:\VS projects\12.1.C++\12.1.C++.cpp"

void ProcessBIN1(const char* fname, const char* gname);

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestLab121
{
	TEST_CLASS(UnitTestLab121)
	{
	public:

		TEST_METHOD(TestProcessBIN1_RemovesDigits)
		{
			const char* inFile = "test_input.bin";
			const char* outFile = "test_output.bin";

			string inputData = "a1b2c3!@#09";
			{
				ofstream fout(inFile, ios::binary);
				for (char ch : inputData)
				{
					fout.write(&ch, sizeof(ch));
				}
			}

			ProcessBIN1(inFile, outFile);

			string actualOutput = "";
			{
				ifstream fin(outFile, ios::binary);
				char c;
				while (fin.read(&c, sizeof(c)))
				{
					actualOutput += c;
				}
			}

			string expectedOutput = "abc!@#";
			Assert::AreEqual(expectedOutput, actualOutput);

			remove(inFile);
			remove(outFile);
		}
	};
}