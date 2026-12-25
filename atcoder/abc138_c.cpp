#include <bits/stdc++.h>
using namespace std;

// This program finds the maximum possible value of the last ingredient
// by always combining the two smallest values first (Huffman coding principle).

int main() {
    int N;
    cin >> N;
    vector<double> v(N);
    for (int i = 0; i < N; ++i) {
        cin >> v[i];
    }
    // Use a min-heap (priority_queue with greater) to always combine the two smallest
    priority_queue<double, vector<double>, greater<double>> pq;
    for (int i = 0; i < N; ++i) {
        pq.push(v[i]);
    }
    while (pq.size() > 1) {
        double a = pq.top(); pq.pop();
        double b = pq.top(); pq.pop();
        double c = (a + b) / 2.0;
        pq.push(c);
    }
    // Output with sufficient precision
    cout << fixed << setprecision(10) << pq.top() << endl;
    return 0;
}
