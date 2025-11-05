#include "pch.h"
#include "CppUnitTest.h"
#include "../7.3rec/7.3rec.cpp"   // шл€х до твого основного файлу

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest
{
	TEST_CLASS(UnitTest62iter)
	{
	public:

		TEST_METHOD(Test_CountColWithoutZero)
		{
			const int rowCount = 3;
			const int colCount = 3;
			int count = 0;

			int** a = new int* [rowCount];
			for (int i = 0; i < rowCount; i++)
				a[i] = new int[colCount];

			// ћатриц€ без нул≥в у першому ≥ третьому стовпц€х
			int data[3][3] = {
				{1, 0, 2},
				{3, 4, 5},
				{6, 0, 7}
			};

			for (int i = 0; i < rowCount; i++)
				for (int j = 0; j < colCount; j++)
					a[i][j] = data[i][j];

			bool result = CountColWithoutZero(a, rowCount, colCount, count);

			Assert::IsTrue(result);
			Assert::AreEqual(2, count); // два стовпц≥ без нул≥в

			for (int i = 0; i < rowCount; i++)
				delete[] a[i];
			delete[] a;
		}

		TEST_METHOD(Test_RowCharacteristic)
		{
			int row[] = { 2, 5, 6, -4, 7 }; // парн≥ додатн≥: 2 ≥ 6
			int sum = RowCharacteristic(row, 5);
			Assert::AreEqual(8, sum);
		}
	};
}

