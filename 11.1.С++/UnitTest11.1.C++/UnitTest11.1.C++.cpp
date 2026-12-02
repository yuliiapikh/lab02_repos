#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstdio>
#include "D:\VS projects\11.1.С++\11.1.С++.cpp"   

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest11_1Cpp
{
    TEST_CLASS(UnitTest11_1Cpp)
    {
    public:
        TEST_METHOD(CountSymbolsTest)
        {
            
            {
                std::ofstream fout("test.txt");
                fout << "a+b=c\nx-y-z\n2 + 2 = 4\nnone\n";
            }               
            Assert::AreEqual(6, CountSymbols("test.txt"));

            std::remove("test.txt");   
        }
    };
}