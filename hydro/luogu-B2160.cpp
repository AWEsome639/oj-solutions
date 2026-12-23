#include <bits/stdc++.h>
using namespace std;

struct Patient {
    string id;
    int age;
    int order; // Registration order
};

bool compare(const Patient &a, const Patient &b) {
    if (a.age >= 60 && b.age >= 60) {
        if (a.age == b.age) {
            return a.order < b.order; // Older patients with the same age are sorted by registration order
        }
        return a.age > b.age; // Older patients are prioritized
    }
    if (a.age >= 60) return true; // Elderly patients are prioritized
    if (b.age >= 60) return false;
    return a.order < b.order; // Non-elderly patients are sorted by registration order
}

int main() {
    int n;
    cin >> n;
    vector<Patient> patients(n);
    for (int i = 0; i < n; ++i) {
        cin >> patients[i].id >> patients[i].age;
        patients[i].order = i; // Record the registration order
    }

    sort(patients.begin(), patients.end(), compare);

    for (const auto &p : patients) {
        cout << p.id << endl;
    }

    return 0;
}
