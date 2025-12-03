#include "pch.h"
#include "CppUnitTest.h"
#include "../pr10.3/pr10.3.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestSortFunction_AlphabeticalOrder)
		{
			const int N = 3;
			Price* p = new Price[N];

			strcpy_s(p[0].nazva, "Цукерки");
			strcpy_s(p[0].magazin, "Сільпо");
			p[0].vartist = 150.50;

			strcpy_s(p[1].nazva, "Абрикос");
			strcpy_s(p[1].magazin, "АТБ");
			p[1].vartist = 55.00;

			strcpy_s(p[2].nazva, "Банани");
			strcpy_s(p[2].magazin, "Фора");
			p[2].vartist = 42.00;

			Sort(p, N);

			string expectedFirst = "Абрикос";
			string expectedSecond = "Банани";
			string expectedThird = "Цукерки";

			Assert::AreEqual(expectedFirst, string(p[0].nazva), L"Перший елемент має бути Абрикос");
			Assert::AreEqual(expectedSecond, string(p[1].nazva), L"Другий елемент має бути Банани");
			Assert::AreEqual(expectedThird, string(p[2].nazva), L"Третій елемент має бути Цукерки");

			delete[] p;
		}
	};
}