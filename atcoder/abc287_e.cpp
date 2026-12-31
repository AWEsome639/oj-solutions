#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if(!(cin>>N)) return 0;
    vector<string> s(N);
    for(int i=0;i<N;i++) cin>>s[i];
    vector<int> ord(N);
    for(int i=0;i<N;i++) ord[i]=i;
    sort(ord.begin(), ord.end(), [&](int a, int b){ return s[a] < s[b]; });
    vector<int> ans(N, 0);
    for(int k=0;k<N;k++){
        int i = ord[k];
        if(k>0){
            int j = ord[k-1], c=0, m=(int)min(s[i].size(), s[j].size());
            while(c<m && s[i][c]==s[j][c]) c++;
            ans[i] = max(ans[i], c);
        }
        if(k+1<N){
            int j = ord[k+1], c=0, m=(int)min(s[i].size(), s[j].size());
            while(c<m && s[i][c]==s[j][c]) c++;
            ans[i] = max(ans[i], c);
        }
    }
    for(int i=0;i<N;i++) cout << ans[i] << "\n";
    return 0;
}
