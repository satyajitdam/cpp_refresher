#include <iostream>
#include <string>
#include <vector>

using namespace std;

// example of inline initialization and constructor chaining
class BankAcct {
    private:
    string accountHolder;
    double balance = 0.00;  // initialize inline
    int id = generateId();  // initialize with fn call

    static int generateId() {
        static int counter = 0;
        return ++counter;
    }

    public:
        BankAcct(const string& holder) { BankAcct(holder, 0, 0); }  // ctor can chain
        BankAcct(const string& holder, double bal) { BankAcct(holder, bal, generateId()); }
        BankAcct(const string& holder, double bal, int identifier) : accountHolder(holder), balance(bal), id(identifier) {}

};

int main() {
    BankAcct acct1("Alice");
    BankAcct acct2("Bob", 100.0);
    BankAcct acct3("Charlie", 200.0, 42);

    // uniform initializations
    const int val{3};   // uniform initialization of a constant
    int arr[]{1, 2, val, val+3}; // uniform initialization of array
    struct coord { int x; int y; };
    coord point{10, 20};  // uniform initialization of struct instance
    BankAcct acct4{"David", 4000};  // uniform initialization of BankAcct instance
    vector<int> nums{10, 20, 30};  // uniform initialization of vector
    nums.insert(nums.end(), {40, 50, 60});  // insert multiple elements into the vector
    nums = {70, 80, 90};  // assign new values
    return 0;
}
