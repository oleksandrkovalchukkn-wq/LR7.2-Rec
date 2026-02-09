#include "pch.h"
#include "CppUnitTest.h"
#include "../LR7.2-Rec/LR7.2-Rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			int rows = 3;
			int cols = 1;

			int** a = new int* [rows];
			for (int i = 0; i < rows; i++) a[i] = new int[cols];

			a[0][0] = 10;
			a[1][0] = 50; 
			a[2][0] = 5;

			int resultIndex = FindMaxRow(a, rows, 0);

			Assert::AreEqual(1, resultIndex);

			for (int i = 0; i < rows; i++) delete[] a[i];
			delete[] a;
		}
	};
}
