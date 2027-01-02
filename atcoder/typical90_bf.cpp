#include <bits/stdc++.h>
using namespace std;
int nxt(int x){int y=0,t=x;while(t>0){y+=t%10;t/=10;}return (x+y)%100000;}
int main(){int N;long long K;if(scanf("%d %lld",&N,&K)!=2)return 0;
 vector<int>first(100000,-1),seq; 
 int x=N,step=0;
 while(first[x]==-1){first[x]=step;seq.push_back(x);x=nxt(x);step++;}
 long long idx;
 if(K<step)idx=K;
 else{long long cyc=step-first[x];idx=first[x]+(K-first[x])%cyc;}
 printf("%d\n",seq[idx]);return 0;}
