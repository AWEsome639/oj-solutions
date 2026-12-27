#include <bits/stdc++.h>
using namespace std;

// Entry struct to hold name and age
struct Entry {
    string name;
    int age;
};

int main() {
    vector<Entry> entries;
    string name;
    int age;
    // Read input until EOF
    while (cin >> name >> age) {
        entries.push_back({name, age});
    }
    // Sort by age descending, then name ascending
    sort(entries.begin(), entries.end(), [](const Entry &a, const Entry &b) {
        if (a.age != b.age) return a.age > b.age;
        return a.name < b.name;
    });
    // Output names line by line
    for (const auto &e : entries) {
        cout << e.name << '\n';
    }
    return 0;
}
