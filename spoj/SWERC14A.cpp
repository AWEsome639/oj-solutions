#include <bits/stdc++.h>
using namespace std;

struct Column {
    vector<int> letters;
    vector<int> coeff;
    int result;
};

int n;
vector<string> words;
int letterId[26];
int leadLetter[10];
int digitOf[10];
bool usedDigit[10];
vector<Column> columns;
long long answer;

void dfsColumn(int col, int carry);

void assignTerms(int col, int pos, int carry, int partialSum) {
    const Column &c = columns[col];

    if (pos == (int)c.letters.size()) {
        int total = carry + partialSum;
        int need = total % 10;
        int nextCarry = total / 10;
        int r = c.result;

        if (digitOf[r] != -1) {
            if (digitOf[r] == need) {
                dfsColumn(col + 1, nextCarry);
            }
        } else {
            if (!usedDigit[need] && !(leadLetter[r] && need == 0)) {
                digitOf[r] = need;
                usedDigit[need] = true;
                dfsColumn(col + 1, nextCarry);
                usedDigit[need] = false;
                digitOf[r] = -1;
            }
        }
        return;
    }

    int id = c.letters[pos];
    int coef = c.coeff[pos];

    if (digitOf[id] != -1) {
        assignTerms(col, pos + 1, carry, partialSum + coef * digitOf[id]);
    } else {
        for (int d = 0; d <= 9; ++d) {
            if (usedDigit[d]) continue;
            if (leadLetter[id] && d == 0) continue;

            digitOf[id] = d;
            usedDigit[d] = true;
            assignTerms(col, pos + 1, carry, partialSum + coef * d);
            usedDigit[d] = false;
            digitOf[id] = -1;
        }
    }
}

void dfsColumn(int col, int carry) {
    if (col == (int)columns.size()) {
        if (carry == 0) ++answer;
        return;
    }

    assignTerms(col, 0, carry, 0);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    words.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> words[i];
    }

    fill(begin(letterId), end(letterId), -1);
    fill(begin(leadLetter), end(leadLetter), 0);
    fill(begin(digitOf), end(digitOf), -1);
    fill(begin(usedDigit), end(usedDigit), false);

    int letterCount = 0;

    for (int i = 0; i < n; ++i) {
        for (char ch : words[i]) {
            int id = ch - 'A';
            if (letterId[id] == -1) {
                letterId[id] = letterCount++;
            }
        }
        leadLetter[letterId[words[i][0] - 'A']] = 1;
    }

    int resultLen = (int)words[n - 1].size();
    columns.resize(resultLen);

    for (int col = 0; col < resultLen; ++col) {
        int coef[10] = {0};

        for (int i = 0; i < n - 1; ++i) {
            int len = (int)words[i].size();
            if (col < len) {
                char ch = words[i][len - 1 - col];
                ++coef[letterId[ch - 'A']];
            }
        }

        for (int id = 0; id < letterCount; ++id) {
            if (coef[id] != 0) {
                columns[col].letters.push_back(id);
                columns[col].coeff.push_back(coef[id]);
            }
        }

        char rch = words[n - 1][resultLen - 1 - col];
        columns[col].result = letterId[rch - 'A'];
    }

    answer = 0;
    dfsColumn(0, 0);

    cout << answer << '\n';
    return 0;
}
