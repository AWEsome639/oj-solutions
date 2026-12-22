#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while(T--) {
        int n;
        cin >> n;
        vector<long long> arr(n);
        for(int i=0;i<n;++i) cin >> arr[i];
        int maxlen = 1, curlen = 1;
        for(int i=1;i<n;++i) {
            if(arr[i]==arr[i-1])
                ++curlen;
            else
                curlen = 1;
            if(curlen > maxlen)
                maxlen = curlen;
        }
        cout << maxlen << endl;
    }
    return 0;
}