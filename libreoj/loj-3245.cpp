#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;
    static char s[100005];
    scanf("%d",&n);
    scanf("%s",s);
    int bestL=1,bestR=1,bestLen=1;
    double bestRatio=1e18;
    for(int d=1;d<=26;d++){
        int freq[26]={0}, dis=0, l=0, len=0, bl=0, br=0;
        for(int r=0;r<n;r++){
            int c=s[r]-'a';
            if(freq[c]==0) dis++;
            freq[c]++;
            while(dis>d){
                int z=s[l]-'a';
                freq[z]--;
                if(freq[z]==0) dis--;
                l++;
            }
            if(dis==d && r-l+1>len){
                len=r-l+1; bl=l; br=r;
            }
        }
        if(len==0) continue;
        double ratio=(double)d/len;
        if(ratio<bestRatio-1e-12 || (fabs(ratio-bestRatio)<=1e-12 && len>bestLen)){
            bestRatio=ratio; bestL=bl+1; bestR=br+1; bestLen=len;
        }
    }
    printf("%d %d\n",bestL,bestR);
    return 0;
}
// Time: O(26 n), Memory: O(n)
