#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);vector<int>A(N);
 for(int i=0;i<N;i++)scanf("%d",&A[i]);
 vector<int> inc(N),dec(N);
 { vector<int> t; for(int i=0;i<N;i++){ int pos=(int)(lower_bound(t.begin(),t.end(),A[i])-t.begin()); if(pos==(int)t.size())t.push_back(A[i]); else t[pos]=A[i]; inc[i]=pos+1; } }
 { vector<int> t; for(int i=N-1;i>=0;i--){ int pos=(int)(lower_bound(t.begin(),t.end(),A[i])-t.begin()); if(pos==(int)t.size())t.push_back(A[i]); else t[pos]=A[i]; dec[i]=pos+1; } }
 int best=0;for(int i=0;i<N;i++)best=max(best,inc[i]+dec[i]-1);
 printf("%d\n",best);return 0;}
