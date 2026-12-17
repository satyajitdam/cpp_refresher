#include <iostream>
#include <vector>

void autovec() {
    std::vector<int> vec{1,3,5,7,9};
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    for (const auto& val : vec) {
        std::cout << val << " ";
    }
    std::cout << std::endl;
}

int main() {
    std::cout << "Hello, World!" << std::endl;
    autovec();
    return 0;
}