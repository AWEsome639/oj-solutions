#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){int r,c;scanf("%d %d",&r,&c);string all;char buf[64];for(int i=0;i<r;i++){scanf("%s",buf);all+=buf;}sort(all.begin(),all.end());for(int i=0;i<r;i++){fwrite(all.data()+i*c,1,c,stdout);putchar('\n');}}return 0;}
