#include <bits/stdc++.h>
using namespace std;

map<char, vector<string>> G;
map<char, set<char>> FIRST, FOLLOW;
map<char, map<char, string>> table;
int id = 0;

char newNT() {
    return char('A' + (++id));
}

// Remove immediate left recursion
void removeLeftRecursion() {
    vector<pair<char, vector<string>>> add;

    for (auto &[A, p] : G) {
        vector<string> alpha, beta;

        for (string s : p)
            (s[0] == A ? alpha : beta).push_back(s);

        if (alpha.empty()) continue;

        char B = newNT();
        vector<string> nb;

        for (string s : beta) nb.push_back(s + B);
        vector<string> na;

        for (string s : alpha)
            na.push_back(s.substr(1) + B);

        na.push_back("#");
        add.push_back({B, na});
        G[A] = nb;
    }

    for (auto &[A, p] : add) G[A] = p;
}

// Left factoring
void leftFactoring() {
    bool changed = true;

    while (changed) {
        changed = false;

        for (auto &[A, p] : G) {
            if (p.size() < 2) continue;

            string prefix;
            for (int i = 0; i < (int)p.size(); i++)
                for (int j = i + 1; j < (int)p.size(); j++) {
                    string q;
                    int k = 0;
                    while (k < p[i].size() && k < p[j].size()
                           && p[i][k] == p[j][k])
                        q += p[i][k++];
                    if (q.size() > prefix.size()) prefix = q;
                }

            if (prefix.empty()) continue;

            char B = newNT();
            vector<string> np, nb;

            for (string s : p) {
                if (s.substr(0, prefix.size()) == prefix) {
                    string rest = s.substr(prefix.size());
                    nb.push_back(rest.empty() ? "#" : rest);
                } else np.push_back(s);
            }

            np.push_back(prefix + B);
            G[A] = np;
            G[B] = nb;
            changed = true;
            break;
        }
    }
}

set<char> firstString(string s) {
    set<char> r;
    bool eps = true;

    for (char c : s) {
        if (!isupper(c)) {
            if (c != '#') r.insert(c);
            else r.insert('#');
            eps = false;
            break;
        }

        for (char x : FIRST[c])
            if (x != '#') r.insert(x);

        if (!FIRST[c].count('#')) {
            eps = false;
            break;
        }
    }

    if (eps) r.insert('#');
    return r;
}

void findFirst() {
    bool change = true;
    while (change) {
        change = false;
        for (auto &[A, p] : G)
            for (string s : p) {
                auto f = firstString(s);
                int n = FIRST[A].size();
                FIRST[A].insert(f.begin(), f.end());
                if (n != FIRST[A].size()) change = true;
            }
    }
}

void findFollow(char start) {
    FOLLOW[start].insert('$');
    bool change = true;

    while (change) {
        change = false;
        for (auto &[A, p] : G)
            for (string s : p)
                for (int i = 0; i < s.size(); i++) {
                    char B = s[i];
                    if (!isupper(B)) continue;

                    auto f = i + 1 < s.size()
                           ? firstString(s.substr(i + 1))
                           : set<char>{'#'};

                    int n = FOLLOW[B].size();
                    for (char c : f)
                        if (c != '#') FOLLOW[B].insert(c);

                    if (f.count('#'))
                        FOLLOW[B].insert(FOLLOW[A].begin(),
                                         FOLLOW[A].end());

                    if (n != FOLLOW[B].size()) change = true;
                }
    }
}

bool makeTable() {
    bool ok = true;

    for (auto &[A, p] : G)
        for (string s : p) {
            auto f = firstString(s);
            for (char c : f)
                if (c != '#') {
                    if (table[A].count(c)) ok = false;
                    table[A][c] = s;
                }

            if (f.count('#'))
                for (char c : FOLLOW[A]) {
                    if (table[A].count(c)) ok = false;
                    table[A][c] = s;
                }
        }

    cout << "\nParsing Table:\n";
    for (auto &[A, row] : table)
        for (auto &[c, s] : row)
            cout << "M[" << A << "," << c << "] = "
                 << A << "->" << s << '\n';

    return ok;
}

void parse(string s, char start) {
    s += '$';
    stack<char> st;
    st.push('$');
    st.push(start);
    int i = 0;

    cout << "\nStack\tInput\tAction\n";
    while (!st.empty()) {
        string v;
        auto t = st;
        while (!t.empty()) v += t.top(), t.pop();

        char A = st.top(), c = s[i];
        cout << v << '\t' << s.substr(i) << '\t';

        if (A == c) {
            st.pop(); i++;
            cout << "Match\n";
        } else if (!isupper(A) || !table[A].count(c)) {
            cout << "REJECT\n"; return;
        } else {
            string r = table[A][c];
            st.pop();
            if (r != "#")
                for (int j = (int)r.size() - 1; j >= 0; j--)
                    st.push(r[j]);
            cout << A << "->" << r << '\n';
        }
    }
    cout << "ACCEPT\n";
}

int main() {
    // Original grammar: E->E+T|T, T->T*F|F, F->(E)|i
    G['E'] = {"E+T", "T"};
    G['T'] = {"T*F", "F"};
    G['F'] = {"(E)", "i"};

    removeLeftRecursion();
    leftFactoring();

    cout << "Transformed Grammar:\n";
    for (auto &[A, p] : G)
        for (string s : p) cout << A << "->" << s << '\n';

    findFirst();
    findFollow('E');

    if (!makeTable()) {
        cout << "Grammar is NOT LL(1)\n";
        return 0;
    }

    parse("i+i*i", 'E');
}
