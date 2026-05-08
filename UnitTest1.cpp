#include "pch.h"
#include "CppUnitTest.h"
#include "../Stack.h" 

#include <string>
#include <stdexcept>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(Constructor_ZeroCapacity_ThrowsInvalidArgument)
        {
            Assert::ExpectException<std::invalid_argument>([] {
                Stack<int> s(0);
                });
        }

        TEST_METHOD(NewStack_IsEmpty)
        {
            Stack<int> s(2);

            Assert::IsTrue(s.empty());
            Assert::AreEqual((size_t)0, s.size());
            Assert::AreEqual((size_t)2, s.capacity());
        }

        TEST_METHOD(PushPop_Int_LIFO)
        {
            Stack<int> s(2);

            s.push(10);
            s.push(20);
            s.push(30); // має викликати resize

            Assert::AreEqual((size_t)3, s.size());
            Assert::AreEqual(30, s.top());

            Assert::AreEqual(30, s.pop());
            Assert::AreEqual(20, s.pop());
            Assert::AreEqual(10, s.pop());

            Assert::IsTrue(s.empty());
        }

        TEST_METHOD(Top_DoesNotRemoveElement)
        {
            Stack<int> s(2);
            s.push(7);

            int t = s.top();

            Assert::AreEqual(7, t);
            Assert::AreEqual((size_t)1, s.size()); // top не видаляє
        }

        TEST_METHOD(Pop_Empty_ThrowsUnderflow)
        {
            Stack<int> s(2);

            Assert::ExpectException<std::underflow_error>([&] {
                s.pop();
                });
        }

        TEST_METHOD(Top_Empty_ThrowsUnderflow)
        {
            Stack<int> s(2);

            Assert::ExpectException<std::underflow_error>([&] {
                s.top();
                });
        }

        TEST_METHOD(Capacity_Grows_WhenFull)
        {
            Stack<int> s(2);

            s.push(1);
            s.push(2);
            s.push(3); // ріст 2 -> 4

            Assert::AreEqual((size_t)4, s.capacity());
            Assert::AreEqual((size_t)3, s.size());
        }

        TEST_METHOD(WorksWith_Double)
        {
            Stack<double> s(2);

            s.push(1.25);
            s.push(2.5);

            Assert::AreEqual(2.5, s.top(), 0.000001);
            Assert::AreEqual(2.5, s.pop(), 0.000001);
            Assert::AreEqual(1.25, s.pop(), 0.000001);
        }

        TEST_METHOD(WorksWith_String)
        {
            Stack<std::string> s(2);

            s.push("Alice");
            s.push("Bob");

            Assert::IsTrue(s.top() == "Bob");
            Assert::IsTrue(s.pop() == "Bob");
            Assert::IsTrue(s.pop() == "Alice");
            Assert::IsTrue(s.empty());
        }
    };
}
