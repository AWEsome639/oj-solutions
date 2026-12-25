#include <bits/stdc++.h>
// Simple base pairing: A<->T, C<->G
int main() {
    char b;
    std::cin >> b;
    if (b == 'A') std::cout << 'T' << '\n';
    else if (b == 'T') std::cout << 'A' << '\n';
    else if (b == 'C') std::cout << 'G' << '\n';
    else if (b == 'G') std::cout << 'C' << '\n';
    return 0;
}
