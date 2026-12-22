#include <bits/stdc++.h>
using namespace std;
int main() {
    string name;
    getline(cin, name);
    if(!name.empty() && name.back()=='\r') name.pop_back();
    cout << "Welcome " << name << " to SIU" << endl;
    return 0;
}