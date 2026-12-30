#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
static int parse(const string &s){ return ((s[0]-'0')*10+(s[1]-'0'))*60+(s[3]-'0')*10+(s[4]-'0'); }
static int need(vector<int> dep, vector<int> ready){
    sort(dep.begin(), dep.end());
    sort(ready.begin(), ready.end());
    size_t p = 0; int ans = 0;
    for (size_t i = 0; i < dep.size(); ++i) {
        int d = dep[i];
        if (p < ready.size() && ready[p] <= d) ++p;
        else ++ans;
    }
    return ans;
}
int main(){
    ios::sync_with_stdio(false); cin.tie(0);
    int N; if(!(cin>>N)) return 0;
    for (int tc = 1; tc <= N; ++tc) {
        int T, NA, NB; cin >> T >> NA >> NB;
        vector<int> depA, rdyA, depB, rdyB;
        for (int i = 0; i < NA; ++i) { string a,b; cin >> a >> b; depA.push_back(parse(a)); rdyB.push_back(parse(b)+T); }
        for (int i = 0; i < NB; ++i) { string a,b; cin >> a >> b; depB.push_back(parse(a)); rdyA.push_back(parse(b)+T); }
        cout << "Case #" << tc << ": " << need(depA, rdyA) << " " << need(depB, rdyB) << "\n";
    }
    return 0;
}
