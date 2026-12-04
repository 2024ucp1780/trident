
#include <bits/stdc++.h>
using namespace std;

vector<string> P = {"S->CC", "C->cC", "C->d"};
using Item = tuple<int, int, char>;

vector<set<Item>> states;
map<pair<int,char>, int> trans;
map<pair<int,char>, string> ACTION;
map<pair<int,char>, int> GOTO;


set<char> first(string s) {
    if (s.empty()) return {};
    if (s[0] == '$') return {'$'};
    if (islower(s[0])) return {s[0]};
    return {'c', 'd'};
}


set<Item> closure(set<Item> I) {
    bool change = true;
    while (change) {
        change = false;
        vector<Item> items(I.begin(), I.end());

        for (auto [p, d, la] : items) {
            string r = P[p].substr(3);
            if (d < r.size() && isupper(r[d])) {
                char B = r[d];
                set<char> look = first(r.substr(d + 1) + la);

                for (int j = 0; j < P.size(); j++)
                    if (P[j][0] == B)
                        for (char a : look)
                            if (I.insert({j, 0, a}).second)
                                change = true;
            }
        }
    }
    return I;
}

set<Item> goTo(set<Item> I, char X) {
    set<Item> J;
    for (auto [p, d, la] : I) {
        string r = P[p].substr(3);
        if (d < r.size() && r[d] == X)
            J.insert({p, d + 1, la});
    }
    return J.empty() ? J : closure(J);
}

void canonical() {
    states.push_back(closure({{0, 0, '$'}}));
    vector<char> symbols = {'S', 'C', 'c', 'd'};

    for (int i = 0; i < states.size(); i++) {
        for (char X : symbols) {
            auto J = goTo(states[i], X);
            if (J.empty()) continue;

            int k = -1;
            for (int j = 0; j < states.size(); j++)
                if (states[j] == J) {
                    k = j;
                    break;
                }

            if (k == -1) {
                k = states.size();
                states.push_back(J);
            }
            trans[{i, X}] = k;
        }
    }
}

void buildTables() {
    for (int i = 0; i < states.size(); i++) {
        for (auto [p, d, la] : states[i]) {
            string r = P[p].substr(3);

            if (d < r.size()) {
                char X = r[d];
                if (trans.count({i, X})) {
                    int j = trans[{i, X}];
                    if (islower(X))
                        ACTION[{i, X}] = "s" + to_string(j);
                    else
                        GOTO[{i, X}] = j;
                }
            } else if (p == 0 && la == '$') {
                ACTION[{i, '$'}] = "acc";
            } else {
                ACTION[{i, la}] = "r" + to_string(p);
            }
        }
    }
}

void printItems() {
    cout << "\nLR(1) ITEM SETS\n";
    for (int i = 0; i < states.size(); i++) {
        cout << "\nI" << i << ":\n";
        for (auto [p, d, la] : states[i]) {
            string r = P[p].substr(3);
            r.insert(d, ".");
            cout << P[p][0] << "->" << r << ", " << la << "\n";
        }
    }
}

void printTables() {
    cout << "\nACTION TABLE\nState\tc\td\t$\n";
    for (int i = 0; i < states.size(); i++) {
        cout << i;
        for (char a : string("cd$")) {
            cout << "\t";
            if (ACTION.count({i, a}))
                cout << ACTION[{i, a}];
            else cout << "-";
        }
        cout << "\n";
    }

    cout << "\nGOTO TABLE\nState\tS\tC\n";
    for (int i = 0; i < states.size(); i++) {
        cout << i;
        for (char a : string("SC")) {
            cout << "\t";
            if (GOTO.count({i, a}))
                cout << GOTO[{i, a}];
            else cout << "-";
        }
        cout << "\n";
    }
}

void parse(string s) {
    s += '$';
    vector<int> st = {0};
    int pos = 0;

    while (true) {
        auto key = make_pair(st.back(), s[pos]);

        if (!ACTION.count(key)) {
            cout << "String Rejected\n";
            return;
        }

        string a = ACTION[key];

        if (a == "acc") {
            cout << "String Accepted\n";
            return;
        }

        if (a[0] == 's') {
            st.push_back(stoi(a.substr(1)));
            pos++;
        } else {
            int p = stoi(a.substr(1));
            string rhs = P[p].substr(3);

            if (st.size() <= rhs.size()) {
                cout << "String Rejected\n";
                return;
            }

            st.resize(st.size() - rhs.size());
            auto g = GOTO.find({st.back(), P[p][0]});

            if (g == GOTO.end()) {
                cout << "String Rejected\n";
                return;
            }
            st.push_back(g->second);
        }
    }
}

int main() {
    canonical();
    buildTables();
    printItems();
    printTables();

    string s;
    cout << "\nEnter string (c/d): ";
    cin >> s;
    parse(s);
    return 0;
}

