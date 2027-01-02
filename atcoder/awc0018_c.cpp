#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,Q; if(scanf("%d %d",&N,&Q)!=2) return 0;
    vector<string> s(N);
    char *buf = new char[200005];
    for(int i=0;i<N;i++){ scanf("%200000s",buf); s[i]=buf; }
    int f[26]; for(int i=0;i<26;i++) f[i]=i;
    for(int j=0;j<Q;j++){
        char a[4],b[4]; scanf("%3s %3s",a,b);
        int A=a[0]-'a', B=b[0]-'a';
        for(int i=0;i<26;i++) if(f[i]==A) f[i]=B;
    }
    for(int i=0;i<N;i++){
        string &t=s[i];
        for(size_t k=0;k<t.size();k++) t[k]='a'+f[t[k]-'a'];
        printf("%s\n",t.c_str());
    }
    return 0;
}
