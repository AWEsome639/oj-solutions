#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        int N,F;
        cin>>N>>F;
        string L;
        cin>>L;
        vector<int> idx(2,0), LF(N);
        int base1=(int)count(L.begin(),L.end(),'0');
        for(int k=0;k<N;k++){
            if(L[k]=='0') LF[k]=idx[0]++;
            else LF[k]=base1+idx[1]++;
        }
        string s(N,'?');
        int cur=0;
        for(int i=N-1;i>=0;i--){ s[i]=L[cur]; cur=LF[cur]; }
        vector<pair<string,int>> rot(N);
        for(int p=0;p<N;p++) rot[p]=make_pair(s.substr(p)+s.substr(0,p),p);
        sort(rot.begin(),rot.end());
        int f=F-1;
        if(f<0) f=0;
        if(f>=N) f=N-1;
        cout<<rot[f].first<<'\n';
    }
    return 0;
}
