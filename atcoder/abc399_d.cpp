#include <bits/stdc++.h>
using namespace std;
int main(){
 int T; scanf("%d",&T);
 while(T--){
   int N; scanf("%d",&N); int n2=2*N; vector<int>A(n2);
   vector<int> p1(N+1,-1), p2(N+1,-1);
   for(int i=0;i<n2;i++){ scanf("%d",&A[i]); if(p1[A[i]]==-1) p1[A[i]]=i; else p2[A[i]]=i; }
   vector<long long> v;
   for(int a=1;a<=N;a++){
     int x=p1[a], y=p2[a]; if(y==x+1) continue;
     int yn[2], yc=0, zn[2], zc=0;
     if(x>0) yn[yc++]=x-1; if(x+1<n2) yn[yc++]=x+1;
     if(y>0) zn[zc++]=y-1; if(y+1<n2) zn[zc++]=y+1;
     for(int i=0;i<yc;i++) for(int j=0;j<zc;j++){
       int s=yn[i], t=zn[j]; if(s==t) continue; if(A[s]!=A[t]) continue; if(A[s]==a) continue;
       if(abs(s-t)<=1) continue;
       int b=A[s]; long long key=(long long)min(a,b)*(N+1)+max(a,b);
       v.push_back(key);
     }
   }
   sort(v.begin(),v.end()); v.erase(unique(v.begin(),v.end()),v.end());
   printf("%d\n",(int)v.size());
 }
 return 0;
}
