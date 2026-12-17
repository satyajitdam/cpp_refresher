#include <iostream>
#include <unordered_set>
using namespace std;

// static_assert example
template<typename T>
T add(T x, T y) {
    static_assert(is_integral<T>::value, "Must be integral values");
    return x + y;
}

// use override keyword for virtual functions
class OvrdSuper { public: virtual void foo() { cout << "OvrdSuper::foo" << endl; } };
class OvrdSub : public OvrdSuper { public: virtual void foo() override { cout << "OvrdSub::foo" << endl; } };

// use using instead of typedef
typedef std::unordered_set<int> IntSet;
using IntSetAlias = std::unordered_set<int>;

//variadic templates example
template<typename... Args>
void printAll(Args... args) {
    ((cout << args << " "), ...);
    cout << endl;
}

int main() {
    OvrdSuper* obj = new OvrdSub();
    obj->foo();
    delete obj;

    cout << "3 + 4 = " << add(3, 4) << endl;
    // cout << "a + b = " << add("a", "b") << endl; // throws compile-time error due to static_assert

    IntSet mySet = {1, 2, 3};
    IntSetAlias myAliasSet = mySet;
    for (const auto& val : myAliasSet) { cout << val << " "; }
    cout << endl;

    printAll(1, " = one,", 1.5, " = one point five,", -7, " = minus seven");
    return 0;
}

