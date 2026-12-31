#include <cstdio>
#include <string>
#include <iostream>
#include <algorithm>
using namespace std;
int main(){
    int n; 
    if(scanf("%d",&n)!=1) return 0;
    string s; cin>>s;
    string B="ABXY";
    int best=n;
    for(int a=0;a<4;a++)for(int b=0;b<4;b++)for(int c=0;c<4;c++)for(int d=0;d<4;d++){
        char p1=B[a],p2=B[b],q1=B[c],q2=B[d];
        int i=0,cnt=0;
        while(i<n){
            if(i+1<n && ((s[i]==p1&&s[i+1]==p2)||(s[i]==q1&&s[i+1]==q2))){i+=2;cnt++;}
            else {i+=1;cnt++;}
        }
        best=min(best,cnt);
    }
    printf("%d\n",best);
    return 0;
}
