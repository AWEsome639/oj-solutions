#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    scanf("%d", &N);
    set<int> sheet;
    for (int i = 0; i < N; ++i) {
        int a;
        scanf("%d", &a);
        // If a is on the sheet, erase it; else, write it
        if (sheet.count(a)) {
            sheet.erase(a);
        } else {
            sheet.insert(a);
        }
    }
    // Output the number of numbers on the sheet
    printf("%d\n", (int)sheet.size());
    return 0;
}
