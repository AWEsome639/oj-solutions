#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(!(cin>>N)) return 0;
    static long long freq[19][19];
    memset(freq,0,sizeof(freq));
    for(int t=0;t<N;++t){
        string s; cin>>s;
        size_t p=s.find('.');
        string ip = (p==string::npos? s : s.substr(0,p));
        string fp = (p==string::npos? string() : s.substr(p+1));
        while(fp.size()<9) fp.push_back('0');
        fp = fp.substr(0,9);
        long long v = 0;
        for(char c: ip) v = v*10 + (c-'0');
        for(char c: fp) v = v*10 + (c-'0');
        int c2=0,c5=0;
        while(v%2==0 && c2<18){ v/=2; ++c2; }
        while(v%5==0 && c5<18){ v/=5; ++c5; }
        ++freq[c2][c5];
    }
    long long ans=0;
    for(int i=0;i<19;++i) for(int j=0;j<19;++j){
        long long f1=freq[i][j];
        if(!f1) continue;
        for(int k=0;k<19;++k) for(int l=0;l<19;++l){
            if(i+j<0) continue;
            if(k<i || (k==i && l<j)) continue;   // count each unordered pair once
            if(i+k<18 || j+l<18) continue;
            if(i==k && j==l) ans += f1*(f1-1)/2;
            else ans += f1*freq[k][l];
        }
    }
    cout << ans << "\n";
    return 0;
}
