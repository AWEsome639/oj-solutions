#include <bits/stdc++.h>
using namespace std;

// Function to count number of moves to reduce n to 0
int count_moves(int n) {
    int moves = 0;
    while (n > 0) {
        if (n % 2 == 1) {
            n -= 1;
        } else {
            n /= 2;
        }
        moves++;
    }
    return moves;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        int moves = 0;
        int x = n;
        // Count moves: number of set bits + number of bits - 1
        // Each odd: subtract 1 (set bit), each even: divide by 2 (bit shift)
        // So moves = popcount(n) + floor(log2(n))
        int bits = 0, setbits = 0;
        int temp = x;
        while (temp) {
            bits++;
            if (temp & 1) setbits++;
            temp >>= 1;
        }
        if (n == 0) moves = 0;
        else moves = setbits + bits - 1;
        // First player wins if moves is odd
        if (moves % 2 == 1) {
            puts("Aayush");
        } else {
            puts("Akash");
        }
    }
    return 0;
}
