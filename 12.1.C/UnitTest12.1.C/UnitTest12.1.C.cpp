#include "pch.h"
#include "CppUnitTest.h"
#include <stdio.h>
#include <string.h>
#include "D:/VS projects/12.1.C/12.1.c"

void ProcessBIN1(const char* fname, const char* gname);

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab121C
{
	TEST_CLASS(UnitTestLab121C)
	{
	public:

		TEST_METHOD(TestProcessBIN1_C_RemovesDigits)
		{
			const char* inFile = "test_c_in.bin";
			const char* outFile = "test_c_out.bin";

			const char* inputData = "Hello0129_World!@#";
			FILE* fin = fopen(inFile, "wb");
			Assert::IsNotNull(fin);
			fwrite(inputData, sizeof(char), strlen(inputData), fin);
			fclose(fin);

			ProcessBIN1(inFile, outFile);

			char actualOutput[100] = { 0 };
			FILE* fout = fopen(outFile, "rb");
			Assert::IsNotNull(fout);
			size_t bytesRead = fread(actualOutput, sizeof(char), sizeof(actualOutput) - 1, fout);
			actualOutput[bytesRead] = '\0';
			fclose(fout);

			Assert::AreEqual("Hello_World!@#", actualOutput);

			remove(inFile);
			remove(outFile);
		}
	};
}