#include <bits/stdc++.h>
using namespace std;
int main(){
    string S; if(!(cin>>S)) return 0;
    int n=(int)S.size();
    string R=S; reverse(R.begin(),R.end());
    string T=R; T.push_back('#'); T+=S;
    int m=(int)T.size();
    vector<int> pi(m,0);
    for(int i=1;i<m;i++){
        int j=pi[i-1];
        while(j>0 && T[i]!=T[j]) j=pi[j-1];
        if(T[i]==T[j]) j++;
        pi[i]=j;
    }
    int len=pi[m-1];
    cout<<S<<R.substr(len)<<"\n";
    return 0;
}
