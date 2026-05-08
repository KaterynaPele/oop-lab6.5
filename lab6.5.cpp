#include <iostream>
#include <limits>
#include <string>
#include "Stack.h"

template <typename N>
N readNumber(const std::string& prompt) {
    N value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Try again.\n";
    }
}

std::string readString(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin >> std::ws, s);
    return s;
}

template <typename T>
T readValue();

template <>
int readValue<int>() {
    return readNumber<int>("Enter int value: ");
}

template <>
double readValue<double>() {
    return readNumber<double>("Enter double value: ");
}

template <>
std::string readValue<std::string>() {
    return readString("Enter string value: ");
}

template <typename T>
void runDemo(const std::string& typeName) {
    std::cout << "\n=== Stack<" << typeName << "> demo ===\n";

    while (true) {
        std::size_t cap = readNumber<std::size_t>("Enter initial capacity: ");
        try {
            Stack<T> st(cap);
            bool run = true;

            while (run) {
                std::cout << "\n1 - Push\n2 - Pop\n3 - Top\n4 - Info\n0 - Finish this demo\n";
                int cmd = readNumber<int>("Choose: ");

                try {
                    if (cmd == 1) {
                        T v = readValue<T>();
                        st.push(v);
                        std::cout << "Pushed.\n";
                    }
                    else if (cmd == 2) {
                        std::cout << "Popped: " << st.pop() << "\n";
                    }
                    else if (cmd == 3) {
                        std::cout << "Top: " << st.top() << "\n";
                    }
                    else if (cmd == 4) {
                        std::cout << "Size = " << st.size()
                            << ", Capacity = " << st.capacity()
                            << ", Empty = " << (st.empty() ? "yes" : "no") << "\n";
                    }
                    else if (cmd == 0) {
                        run = false;
                    }
                    else {
                        std::cout << "Unknown command.\n";
                    }
                }
                catch (const std::exception& e) {
                    std::cout << "Exception: " << e.what() << "\n";
                }
            }

            while (!st.empty()) st.pop();
            try { st.pop(); }
            catch (const std::exception& e) {
                std::cout << "Expected exception (pop): " << e.what() << "\n";
            }
            try { st.top(); }
            catch (const std::exception& e) {
                std::cout << "Expected exception (top): " << e.what() << "\n";
            }

            break;
        }
        catch (const std::exception& e) {
            std::cout << "Exception: " << e.what() << "\n";
        }
    }
}

int main() {
    std::cout << "Lab work, variant 19\n";
    std::cout << "Target class: Stack<T>\n";
    std::cout << "Server class: DynamicArray<T>\n";

    runDemo<int>("int");
    runDemo<double>("double");
    runDemo<std::string>("std::string");

    std::cout << "\nProgram finished.\n";
    return 0;
}
