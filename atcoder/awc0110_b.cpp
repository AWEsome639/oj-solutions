#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N, K; cin >> N >> K;
    vector<long long> s(N);
    for (int i=0;i<N;i++) cin >> s[i];
    vector<long long> out;
    int i = 0;
    while (i < N){
        int j = i;
        while (j < N && s[j] == s[i]) j++;
        if (j - i >= K) for (int t=i;t<j;t++) out.push_back(s[t]);
        i = j;
    }
    for (size_t k=0;k<out.size();k++){
        if (k) cout << " ";
        cout << out[k];
    }
    cout << "\n";
    return 0;
}
