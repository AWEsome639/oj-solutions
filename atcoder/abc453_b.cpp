#include <bits/stdc++.h>
using namespace std;
int main(){int T,X;if(scanf("%d %d",&T,&X)!=2)return 0;vector<int>A(T+1);for(int i=0;i<=T;i++)scanf("%d",&A[i]);
 int last=A[0];printf("0 %d\n",last);
 for(int i=1;i<=T;i++){int d=A[i]-last;if(d<0)d=-d;if(d>=X){printf("%d %d\n",i,A[i]);last=A[i];}}
 return 0;}
