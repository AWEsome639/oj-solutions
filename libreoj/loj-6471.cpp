#include <bits/stdc++.h>
using namespace std;

struct Rec {
    int sug[3];
    int cnt;
    int pl[3];
    char resp[3];
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    bool inHand[21] = {false};
    for (int i = 0; i < 5; i++) {
        string s;
        cin >> s;
        inHand[s[0] - 'A'] = true;
    }
    vector<Rec> recs(n);
    for (int i = 0; i < n; i++) {
        string s0, s1, s2;
        cin >> s0 >> s1 >> s2;
        recs[i].sug[0] = s0[0] - 'A';
        recs[i].sug[1] = s1[0] - 'A';
        recs[i].sug[2] = s2[0] - 'A';
        int prop = i % 4 + 1;
        int q = prop;
        string line;
        getline(cin, line);
        stringstream ss(line);
        string tok;
        int cnt = 0;
        while (cnt < 3 && (ss >> tok)) {
            recs[i].pl[cnt] = (q % 4) + 1;
            q = recs[i].pl[cnt];
            recs[i].resp[cnt] = tok[0];
            cnt++;
        }
        recs[i].cnt = cnt;
    }

    int pc[1 << 13];
    pc[0] = 0;
    for (int i = 1; i < (1 << 13); i++) pc[i] = pc[i >> 1] + (i & 1);

    int handSize[5] = {0, 5, 5, 4, 4};
    bool possibleS[6] = {false}, possibleW[6] = {false}, possibleR[9] = {false};

    int hr, hw, hm;
    bool doneAll = false;
    for (hr = 0; hr < 6 && !doneAll; hr++) {
        if (inHand[hr]) continue;
        for (hw = 6; hw < 12 && !doneAll; hw++) {
            if (inHand[hw]) continue;
            for (hm = 12; hm < 21; hm++) {
                if (inHand[hm]) continue;
                bool hidden[21] = {false};
                hidden[hr] = hidden[hw] = hidden[hm] = true;

                int fixedOwner[21] = {0};
                int fixedCnt[5] = {0};
                bool bad = false;
                for (int i = 0; i < n && !bad; i++) {
                    for (int t = 0; t < recs[i].cnt; t++) {
                        char ch = recs[i].resp[t];
                        if (ch == '-' || ch == '*') continue;
                        int c = ch - 'A';
                        int p = recs[i].pl[t];
                        if (p == 1) {
                            if (!inHand[c]) { bad = true; break; }
                        } else {
                            if (inHand[c] || hidden[c]) { bad = true; break; }
                            if (fixedOwner[c] != 0 && fixedOwner[c] != p) { bad = true; break; }
                            if (fixedOwner[c] == 0) {
                                fixedOwner[c] = p;
                                fixedCnt[p]++;
                            }
                        }
                    }
                }
                if (bad) continue;
                for (int p = 2; p <= 4; p++)
                    if (fixedCnt[p] > handSize[p]) { bad = true; break; }
                if (bad) continue;

                int cardIdx[21];
                for (int c = 0; c < 21; c++) cardIdx[c] = -1;
                vector<int> cards;
                for (int c = 0; c < 21; c++) {
                    if (!inHand[c] && !hidden[c]) {
                        cardIdx[c] = (int)cards.size();
                        cards.push_back(c);
                    }
                }
                int forbidMask[5] = {0, 0, 0, 0, 0};
                for (int i = 0; i < n && !bad; i++) {
                    for (int t = 0; t < recs[i].cnt; t++) {
                        char ch = recs[i].resp[t];
                        int p = recs[i].pl[t];
                        if (ch == '-') {
                            for (int z = 0; z < 3; z++) {
                                int c = recs[i].sug[z];
                                if (p == 1) {
                                    if (inHand[c]) { bad = true; break; }
                                } else {
                                    if (cardIdx[c] >= 0)
                                        forbidMask[p] |= 1 << cardIdx[c];
                                }
                            }
                            if (bad) break;
                        } else if (ch == '*' && p == 1) {
                            bool ok = false;
                            for (int z = 0; z < 3; z++)
                                if (inHand[recs[i].sug[z]]) ok = true;
                            if (!ok) { bad = true; break; }
                        }
                    }
                }
                if (bad) continue;

                vector<int> reqs[5];
                for (int p = 2; p <= 4; p++) {
                    for (int idx = 0; idx < (int)cards.size(); idx++) {
                        int c = cards[idx];
                        if (fixedOwner[c] == p && (forbidMask[p] & (1 << idx))) {
                            bad = true; break;
                        }
                    }
                    if (bad) break;
                }
                if (bad) continue;

                for (int i = 0; i < n && !bad; i++) {
                    for (int t = 0; t < recs[i].cnt; t++) {
                        if (recs[i].resp[t] != '*') continue;
                        int p = recs[i].pl[t];
                        if (p == 1) continue;
                        bool sat = false;
                        int mask = 0;
                        for (int z = 0; z < 3; z++) {
                            int c = recs[i].sug[z];
                            if (inHand[c] || hidden[c]) continue;
                            int idx = cardIdx[c];
                            if (idx < 0) continue;
                            if (fixedOwner[c] == p) { sat = true; break; }
                            if (fixedOwner[c] == 0) mask |= 1 << idx;
                        }
                        if (!sat) {
                            mask &= ~forbidMask[p];
                            if (mask == 0) { bad = true; break; }
                            reqs[p].push_back(mask);
                        }
                    }
                }
                if (bad) continue;

                int freeMask = 0;
                int need[5] = {0, 0, 0, 0, 0};
                for (int p = 2; p <= 4; p++) need[p] = handSize[p] - fixedCnt[p];
                for (int idx = 0; idx < (int)cards.size(); idx++) {
                    int c = cards[idx];
                    if (fixedOwner[c] == 0) freeMask |= 1 << idx;
                }
                int allowed[5] = {0, 0, 0, 0, 0};
                for (int p = 2; p <= 4; p++) {
                    allowed[p] = freeMask & ~forbidMask[p];
                    if (need[p] < 0 || pc[allowed[p]] < need[p]) { bad = true; break; }
                }
                if (bad) continue;
                if (need[2] + need[3] + need[4] != pc[freeMask]) continue;

                vector<int> list2, list3;
                vector<unsigned char> valid4(1 << 13, 0);
                for (int a = 2; a <= 4; a++) {
                    for (int sub = freeMask;; sub = (sub - 1) & freeMask) {
                        if (pc[sub] == need[a] && (sub & ~allowed[a]) == 0) {
                            bool okReq = true;
                            for (int r : reqs[a]) {
                                if ((sub & r) == 0) { okReq = false; break; }
                            }
                            if (okReq) {
                                if (a == 2) list2.push_back(sub);
                                else if (a == 3) list3.push_back(sub);
                                else valid4[sub] = 1;
                            }
                        }
                        if (sub == 0) break;
                    }
                }
                bool feasible = false;
                for (int s2 : list2) {
                    if (feasible) break;
                    for (int s3 : list3) {
                        if (s2 & s3) continue;
                        int s4 = freeMask ^ s2 ^ s3;
                        if (valid4[s4]) { feasible = true; break; }
                    }
                }
                if (!feasible) continue;

                possibleS[hr] = true;
                possibleW[hw - 6] = true;
                possibleR[hm - 12] = true;
                int cS = 0, cW = 0, cR = 0;
                for (int i = 0; i < 6; i++) cS += possibleS[i], cW += possibleW[i];
                for (int i = 0; i < 9; i++) cR += possibleR[i];
                if (cS >= 2 && cW >= 2 && cR >= 2) { doneAll = true; break; }
            }
        }
    }

    char out[4];
    int idx = 0;
    bool uS = false;
    int ansS = -1;
    for (int i = 0; i < 6; i++) if (possibleS[i]) { if (!uS) uS = true, ansS = i; else ansS = -2; }
    bool uW = false;
    int ansW = -1;
    for (int i = 0; i < 6; i++) if (possibleW[i]) { if (!uW) uW = true, ansW = i; else ansW = -2; }
    bool uR = false;
    int ansR = -1;
    for (int i = 0; i < 9; i++) if (possibleR[i]) { if (!uR) uR = true, ansR = i; else ansR = -2; }
    out[idx++] = (uS && ansS >= 0) ? char('A' + ansS) : '?';
    out[idx++] = (uW && ansW >= 0) ? char('G' + ansW) : '?';
    out[idx++] = (uR && ansR >= 0) ? char('M' + ansR) : '?';
    out[idx] = 0;
    printf("%s\n", out);
    return 0;
}
