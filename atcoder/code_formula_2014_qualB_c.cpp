#include <bits/stdc++.h>
int main(){
    static char A[1005],B[1005];
    if(scanf("%s",A)!=1) return 0;
    if(scanf("%s",B)!=1) return 0;
    int n=(int)strlen(A);
    int cnt[26]={0};
    for(int i=0;i<n;i++){cnt[A[i]-'a']++;cnt[B[i]-'a']--;}
    for(int i=0;i<26;i++) if(cnt[i]){printf("NO\n");return 0;}
    int dup=0; int c2[26]={0};
    for(int i=0;i<n;i++) if(++c2[A[i]-'a']>=2) dup=1;
    std::vector<int> D;
    for(int i=0;i<n;i++) if(A[i]!=B[i]) D.push_back(i);
    int k=(int)D.size();
    if(k==0){ printf(dup?"YES\n":"NO\n"); return 0; }
    if(k>6){ printf("NO\n"); return 0; }
    std::vector<int> perm(k);
    for(int i=0;i<k;i++) perm[i]=i;
    int best=k+1;
    do{
        bool ok=true;
        for(int i=0;i<k;i++) if(B[D[perm[i]]]!=A[D[i]]){ok=false;break;}
        if(!ok) continue;
        std::vector<char> vis(k,0); int cyc=0;
        for(int i=0;i<k;i++){ if(!vis[i]){ cyc++; int j=i; while(!vis[j]){vis[j]=1;j=perm[j];} } }
        int m=k-cyc; if(m<best) best=m;
    } while(std::next_permutation(perm.begin(),perm.end()));
    if(best>3) printf("NO\n");
    else if(best%2==1) printf("YES\n");
    else printf(dup?"YES\n":"NO\n");
    return 0;
}
