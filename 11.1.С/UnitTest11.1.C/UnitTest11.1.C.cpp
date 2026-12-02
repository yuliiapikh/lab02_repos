#include "pch.h"
#include "CppUnitTest.h"
#include "D:/VS projects/11.1.С/11.1.c"   

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest11_1C
{
    TEST_CLASS(UnitTest11_1C)
    {
    public:
        TEST_METHOD(CountSymbolsTest)
        {
            
            FILE* f = fopen("test.txt", "w");
            fputs("a+b=c\nx-y-z\n2 + 2 = 4\nnone\n", f);
            fclose(f);

            
            Assert::AreEqual(6, CountSymbols("test.txt"));

            remove("test.txt");     
        }
    };
}