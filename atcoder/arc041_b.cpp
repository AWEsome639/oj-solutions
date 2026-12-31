#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<string> b(N);
    for(int i=0;i<N;i++){ char t[1005]; scanf("%s",t); b[i]=string(t); }
    vector<vector<int>> B(N,vector<int>(M)), A(N,vector<int>(M,0));
    for(int i=0;i<N;i++) for(int j=0;j<M;j++) B[i][j]=b[i][j]-'0';
    for(int i=0;i+1<N;i++){
        for(int j=1;j+1<M;j++){
            int v=B[i][j];
            if(i-1>=0) v-=A[i-1][j];
            v-=A[i][j-1];
            v-=A[i][j+1];
            A[i+1][j]=v;
        }
    }
    for(int i=0;i<N;i++){
        string s;
        for(int j=0;j<M;j++) s.push_back(char('0'+A[i][j]));
        printf("%s\n",s.c_str());
    }
    return 0;
}
