#include <bits/stdc++.h>
using namespace std;

struct Card {
    int rank;
    int suit;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int P, M, N;
    while (cin >> P >> M >> N) {
        if (P == 0 && M == 0 && N == 0) break;

        vector<Card> deck(N);
        for (int i = 0; i < N; ++i) {
            int r;
            char s;
            cin >> r >> s;
            int suit;
            if (s == 'C') suit = 0;
            else if (s == 'D') suit = 1;
            else if (s == 'H') suit = 2;
            else suit = 3;
            deck[i] = {r, suit};
        }

        vector<vector<Card>> hands(P);
        int idx = 0;
        for (int p = 0; p < P; ++p) {
            for (int i = 0; i < M; ++i) {
                hands[p].push_back(deck[idx++]);
            }
        }

        Card top = deck[idx++];
        int stockIdx = idx;

        int dir = 1;
        int cur = 0;

        auto cardValue = [](const Card& c) {
            return c.rank * 4 + c.suit;
        };

        auto isPlayable = [&](const Card& c) {
            return (c.rank == top.rank || c.suit == top.suit);
        };

        auto drawCard = [&]() -> Card {
            Card c = deck[stockIdx];
            stockIdx++;
            return c;
        };

        auto applyEffect = [&](const Card& c) {
            if (c.rank == 12) {
                dir = -dir;
                cur = (cur + dir + P) % P;
            } else if (c.rank == 7) {
                for (int i = 0; i < 2; ++i) {
                    hands[(cur + dir + P) % P].push_back(drawCard());
                }
                cur = (cur + 2 * dir + P) % P;
            } else if (c.rank == 1) {
                hands[(cur + dir + P) % P].push_back(drawCard());
                cur = (cur + 2 * dir + P) % P;
            } else if (c.rank == 11) {
                cur = (cur + 2 * dir + P) % P;
            } else {
                cur = (cur + dir + P) % P;
            }
        };

        // initial top effect
        if (top.rank == 12) {
            dir = -dir;
        } else if (top.rank == 7) {
            for (int i = 0; i < 2; ++i) {
                hands[cur].push_back(drawCard());
            }
            cur = (cur + dir + P) % P;
        } else if (top.rank == 1) {
            hands[cur].push_back(drawCard());
            cur = (cur + dir + P) % P;
        } else if (top.rank == 11) {
            cur = (cur + dir + P) % P;
        }

        int winner = -1;
        while (true) {
            vector<Card>& hand = hands[cur];
            int bestIdx = -1;
            int bestVal = -1;
            for (int i = 0; i < (int)hand.size(); ++i) {
                if (isPlayable(hand[i])) {
                    int v = cardValue(hand[i]);
                    if (v > bestVal) {
                        bestVal = v;
                        bestIdx = i;
                    }
                }
            }

            if (bestIdx != -1) {
                Card played = hand[bestIdx];
                hand.erase(hand.begin() + bestIdx);
                top = played;
                if (hand.empty()) {
                    winner = cur + 1;
                    break;
                }
                applyEffect(played);
            } else {
                Card drawn = drawCard();
                hand.push_back(drawn);
                if (isPlayable(drawn)) {
                    hand.pop_back();
                    top = drawn;
                    if (hand.empty()) {
                        winner = cur + 1;
                        break;
                    }
                    applyEffect(drawn);
                } else {
                    cur = (cur + dir + P) % P;
                }
            }
        }

        cout << winner << "\n";
    }

    return 0;
}
