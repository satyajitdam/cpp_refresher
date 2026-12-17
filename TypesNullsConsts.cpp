#include <iostream>
#include <vector>
#include <typeinfo>

using namespace std;

void useAuto() {
    vector<int> nums{1, 3, 5};
    for (auto it = nums.begin(); it != nums.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
    for (auto it: nums) {
        cout << it << " ";
    }
    cout << endl;
}

void useDecltype() {
    unsigned int x = 42;
    decltype(x) y = x;
    cout << "decltype x = " << typeid(x).name()
        << ", y = " << typeid(y).name() << endl;
}

auto useReturnType(int x, int y) -> int {    // useful in lambdas
    return x*y;
}

void useNulls() {
    const char *p1 = nullptr, *p2 = NULL, *p3 = 0;  // all nulls, prefer nullptr
    if (p1 == p2) cout << "p1 & p2 are both null" << endl;
    if (p1 == p3) cout << "p1 & p3 are both null" << endl;
}

// constexpr: prefix b4 function, indicates return value CAN be computed at compile time
constexpr int multiply(int x, int y) { return x*y; }

// consteval: like constexpr, but MUST eval at compile time
consteval int multiplyCompile(int x, int y) { return x*y; }

constinit int myGlobal = 42;    // make this a compile-time const. For static-storage vars
void useConsts() {
    // constexpr
    cout << "2 * 10 = " << multiply(2, 10) << endl;     // constexpr fn
    constexpr int val = multiply(5, 10);    // constexpr var: compiler will replace code
    cout << "5 * 10 = " << val << endl;
    // consteval
    cout << "2 * 10 = " << multiplyCompile(2, 10) << endl;     // consteval fn. No consteval vars
    // constinit
    cout << "glob = " << myGlobal << ", incremented to " << ++myGlobal << endl;
}

int main() {
    cout << "hello world" << endl;
    useAuto();
    useDecltype();
    cout << "3 * 5 = " << useReturnType(3, 5) << endl;
    useNulls();
    useConsts();
    return 0;
}

