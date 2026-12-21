#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 lll;
void prt(lll x){ if(x==0){printf("0\n");return;} if(x<0){printf("-");x=-x;} string s; while(x>0){s.push_back('0'+(int)(x%10));x/=10;} reverse(s.begin(),s.end()); puts(s.c_str()); }
int main(){int N;ll X,Y;if(scanf("%d %lld %lld",&N,&X,&Y)!=3)return 0;vector<ll>A(N);ll sumA=0,amax=0,amin=LLONG_MAX;for(int i=0;i<N;i++){scanf("%lld",&A[i]);sumA+=A[i];amax=max(amax,A[i]);amin=min(amin,A[i]);}
 ll d=Y-X; ll r=(ll)((lll)(A[0]%d)*(X%d)%d); bool ok=true;for(int i=1;i<N;i++){ll ri=(ll)((lll)(A[i]%d)*(X%d)%d);if(ri!=r){ok=false;break;}}
 if(!ok){printf("-1\n");return 0;}
 ll L=amax*X; ll R=amin*Y;
 // smallest W>=L with W≡r mod d
 ll rem=L%d; ll add=(r-rem+d)%d; lll W0=(lll)L+add;
 if(W0>R){printf("-1\n");return 0;}
 ll Rr=R%d; ll sub=(Rr-r+d)%d; ll Wmax=R-sub;
 lll numer=(lll)N*Wmax-(lll)X*sumA; lll ans=numer/d; prt(ans); return 0;}
