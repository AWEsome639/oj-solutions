#include <bits/stdc++.h>
// Standard input/output and algorithm headers

int main() {
    int a, b, c;
    std::cin >> a >> b >> c;
    // For a standard die, opposite faces sum to 7
    int sum = (7 - a) + (7 - b) + (7 - c);
    std::cout << sum << std::endl;
    return 0;
}
