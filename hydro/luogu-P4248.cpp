#include <bits/stdc++.h>
using namespace std;
static char s[500005];
static int sa[500005], x_[500005], y_[500005], c_[500005], rk_[500005], lcp_[500005], prv_[500005], nxt_[500005];
int main(){
 if(scanf("%s",s)!=1) return 0;
 int n=strlen(s);
 int m=256;
 for(int i=0;i<n;i++) c_[x_[i]=(unsigned char)s[i]]++;
 for(int i=1;i<m;i++) c_[i]+=c_[i-1];
 for(int i=n-1;i>=0;i--) sa[--c_[x_[i]]]=i;
 for(int k=1;;k<<=1){
   int p=0;
   for(int i=n-k;i<n;i++) y_[p++]=i;
   for(int i=0;i<n;i++) if(sa[i]>=k) y_[p++]=sa[i]-k;
   fill(c_,c_+m,0);
   for(int i=0;i<n;i++) c_[x_[y_[i]]]++;
   for(int i=1;i<m;i++) c_[i]+=c_[i-1];
   for(int i=n-1;i>=0;i--) sa[--c_[x_[y_[i]]]]=y_[i];
   for(int i=0;i<n;i++) y_[i]=x_[i];
   x_[sa[0]]=0; p=1;
   for(int i=1;i<n;i++){
     int a=sa[i-1], b=sa[i];
     if(y_[a]==y_[b] && (a+k<n?y_[a+k]:-1)==(b+k<n?y_[b+k]:-1)) x_[b]=p-1; else x_[b]=p++;
   }
   m=p; if(p>=n) break;
 }
 for(int i=0;i<n;i++) rk_[sa[i]]=i;
 int h=0;
 for(int i=0;i<n;i++){
   if(rk_[i]==0) continue;
   int j=sa[rk_[i]-1];
   while(i+h<n && j+h<n && s[i+h]==s[j+h]) h++;
   lcp_[rk_[i]]=h;
   if(h>0) h--;
 }
 // sum of subarray minimums over lcp_[1..n-1]
 long long sum=0;
 vector<int> st;
 for(int i=1;i<n;i++){ while(!st.empty() && lcp_[st.back()]>=lcp_[i]) st.pop_back(); prv_[i]=st.empty()?0:st.back(); st.push_back(i); }
 st.clear();
 for(int i=n-1;i>=1;i--){ while(!st.empty() && lcp_[st.back()]>lcp_[i]) st.pop_back(); nxt_[i]=st.empty()?n:st.back(); st.push_back(i); }
 for(int i=1;i<n;i++) sum += (long long)lcp_[i]*(i-prv_[i])*(nxt_[i]-i);
 long long ans = (long long)(n-1)*n*(n+1)/2 - 2*sum;
 printf("%lld\n", ans);
 return 0;
}
