#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::string s;
    if (!(std::cin >> s)) return 0;
    std::reverse(s.begin(), s.end());
    std::cout << s << std::endl;
    return 0;
}
