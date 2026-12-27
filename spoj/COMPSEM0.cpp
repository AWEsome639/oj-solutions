#include <bits/stdc++.h>
using namespace std;

int main() {
    int A, B, C;
    cin >> A >> B >> C;
    // Sort the three lengths, take the two largest
    int arr[3] = {A, B, C};
    sort(arr, arr + 3);
    cout << arr[1] * arr[2] << "\n";
    return 0;
}
