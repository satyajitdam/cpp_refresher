// understand l-value and r-value
// Pre C++11:
// l-value: has a persistent address in memory. Could be a var, or even fn returning say int*
// r-value: temporary object, does not have a persistent address in memory
// Post C++11:
// lvalue: same as above
// xvalue: an "expiring" value, typically the result of a move operation
// glvalue: general l-value, includes both lvalues and xvalues
// prvalue: pure r-value, temporary object that does not have a persistent address in memory
// rvalue: includes both xvalues and prvalues. Rvalue references (&&) can bind to rvalues

#include <iostream>
#include <string>
#include <vector>
#include <utility>  // for std::move

using namespace std;

class MyStr {
    private: string s;
    public:
        MyStr(const string& str) : s(str) {}
        MyStr(string&& str) : s(move(str)) {}
        MyStr(const MyStr& other) : s(other.s) { cout << "copy ctor called" << endl; }   // copy constructor
        MyStr(MyStr&& other) : s(move(other.s)) { cout << "move ctor called" << endl; }  // move constructor
        MyStr& operator=(MyStr&& other) {
            cout << "move assignment called" << endl;
            s = move(other.s);
            return *this;
        }
        const string& value() const { return s; }
};

// count: const&. Can take a lvalue or rvalue since not modifying it
// values: only lvalue reference, since changing the contents (but no move involved)
// rvalStr: rvalue reference, since its data will be moved to another
void getValue(const int& lrval_count, vector<int>& lval_values, MyStr&& rvalStr) {
    for (auto i = 0; i < lrval_count; ++i) {
        int val;
        cout << "Enter a value: ";
        cin >> val;
        lval_values.push_back(val);
    }

    MyStr localStr(move(rvalStr));
    cout << "Local str: " << localStr.value() << endl;
    cout << "Rvalue str: " << rvalStr.value() << endl;
}

template<typename T>
void myswap(T& a, T& b) {
    T temp = move(a);   // move() converts a to r-value, so contents can move into temp
    a = move(b);        // move contents of b into a
    b = move(temp);     // move contents of temp into b
    // no copy constructors called
}

int main() {
    MyStr s1("Hello");
    MyStr s2(s1);       // copy constructor
    MyStr s3(move(s1)); // move constructor

    vector<int> newVals;
    getValue(5, newVals, MyStr("Temporary"));
    cout << "You entered: ";
    for (const auto& val : newVals) { cout << val << " "; }
    cout << endl;

    MyStr a("AAA"), b("BBB");
    cout << "Before swap: ";
    cout << a.value() << " " << b.value() << endl;
    myswap(a, b);
    cout << "After swap: ";
    cout << a.value() << " " << b.value() << endl;
}
