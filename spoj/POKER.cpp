#include <bits/stdc++.h>
using namespace std;

// Map rank character to integer value (A=14, K=13, ..., 2=2)
int rank_value(char c) {
    if (c == 'A') return 14;
    if (c == 'K') return 13;
    if (c == 'Q') return 12;
    if (c == 'J') return 11;
    if (c == 'T') return 10;
    return c - '0';
}

// Check if the ranks form a straight (Ace can be high or low)
bool is_straight(vector<int> ranks) {
    sort(ranks.begin(), ranks.end());
    // Normal straight: difference between max and min is 4, all unique
    bool normal = true;
    for (int i = 1; i < 5; ++i)
        if (ranks[i] != ranks[i-1] + 1)
            normal = false;
    if (normal) return true;
    // Ace-low straight: A,2,3,4,5 -> 14,5,4,3,2
    // After sorting: 2,3,4,5,14
    if (ranks == vector<int>{2,3,4,5,14}) return true;
    return false;
}

int main() {
    int T;
    cin >> T;
    string line;
    getline(cin, line); // consume newline
    while (T--) {
        getline(cin, line);
        istringstream iss(line);
        vector<int> ranks;
        vector<char> suits;
        map<int, int> rank_count;
        map<char, int> suit_count;
        for (int i = 0; i < 5; ++i) {
            string card;
            iss >> card;
            int r = rank_value(card[0]);
            char s = card[1];
            ranks.push_back(r);
            suits.push_back(s);
            rank_count[r]++;
            suit_count[s]++;
        }
        // Check for flush
        bool flush = false;
        if (suit_count.size() == 1) flush = true;
        // Check for straight
        bool straight = is_straight(ranks);
        // Royal flush: flush + ranks are 10,J,Q,K,A
        vector<int> rf = {10,11,12,13,14};
        sort(ranks.begin(), ranks.end());
        bool is_royal = flush && (ranks == rf);
        if (is_royal) {
            cout << "royal flush" << endl;
            continue;
        }
        // Straight flush: flush + straight
        if (flush && straight) {
            cout << "straight flush" << endl;
            continue;
        }
        // Four of a kind: one rank appears 4 times
        bool four = false;
        for (auto &p : rank_count)
            if (p.second == 4) four = true;
        if (four) {
            cout << "four of a kind" << endl;
            continue;
        }
        // Full house: one rank appears 3 times, another appears 2 times
        bool three = false, two = false;
        for (auto &p : rank_count) {
            if (p.second == 3) three = true;
            if (p.second == 2) two = true;
        }
        if (three && two) {
            cout << "full house" << endl;
            continue;
        }
        // Flush: all suits same, not straight flush
        if (flush) {
            cout << "flush" << endl;
            continue;
        }
        // Straight: not flush
        if (straight) {
            cout << "straight" << endl;
            continue;
        }
        // Three of a kind: one rank appears 3 times, no full house
        if (three) {
            cout << "three of a kind" << endl;
            continue;
        }
        // Two pairs: two ranks appear 2 times each
        int pairs = 0;
        for (auto &p : rank_count)
            if (p.second == 2) pairs++;
        if (pairs == 2) {
            cout << "two pairs" << endl;
            continue;
        }
        // Pair: one rank appears 2 times
        if (pairs == 1) {
            cout << "pair" << endl;
            continue;
        }
        // High card
        cout << "high card" << endl;
    }
    return 0;
}
