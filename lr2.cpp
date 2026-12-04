
#include <iostream>
#include <stack>
#include <string>
#include <map>
#include <sstream>
#include <vector>
using namespace std;

map<pair<int, char>, string> action;
map<pair<int, char>, int> goTo;

string actRows[30] = {
    "(:s1 i:s5",
    "(:s6 i:s10",
    "$:acc",
    "$:r6 *:s11 +:r6",
    "$:r3 +:s13",
    "$:r8 *:r8 +:r8",
    "(:s6 i:s10",
    "):s16",
    "):r6 *:s17 +:r6",
    "):r3 +:s19",
    "):r8 *:r8 +:r8",
    "(:s1 i:s5",
    "$:r4 +:r4",
    "(:s1 i:s5",
    "$:r1",
    "):s23",
    "$:r7 *:r7 +:r7",
    "(:s6 i:s10",
    "):r4 +:r4",
    "(:s6 i:s10",
    "):r1",
    "$:r6 *:s11 +:r6",
    "$:r3 +:s13",
    "):r7 *:r7 +:r7",
    "):r6 *:s17 +:r6",
    "):r3 +:r3",
    "$:r5 +:r5",
    "$:r2",
    "):r5 +:r5",
    "):r2"
};

string gotoRows[30] = {
    "E:2 F:3 T:4",
    "E:7 F:8 T:9",
    "",
    "Y:12",
    "R:14",
    "",
    "E:15 F:8 T:9",
    "",
    "Y:18",
    "R:20",
    "",
    "F:21",
    "",
    "F:3 T:22",
    "",
    "",
    "",
    "F:24",
    "",
    "F:8 T:25",
    "",
    "Y:26",
    "R:27",
    "",
    "Y:28",
    "R:29",
    "",
    "",
    "",
    ""
};

string lhs[] = {
    "", "E", "R", "R", "T",
    "Y", "Y", "F", "F"
};

string rhs[] = {
    "", "TR", "+TR", "", "FY",
    "*FY", "", "(E)", "i"
};

void initialize() {
    for (int i = 0; i < 30; i++) {
        stringstream ss(actRows[i]);
        string token;

        while (ss >> token) {
            int p = token.find(':');
            char c = token[0];
            string val = token.substr(p + 1);
            action[{i, c}] = val;
        }

        stringstream gs(gotoRows[i]);

        while (gs >> token) {
            int p = token.find(':');
            char c = token[0];
            int val = stoi(token.substr(p + 1));
            goTo[{i, c}] = val;
        }
    }
}

void printStack(stack<int> states, stack<char> symbols) {
    vector<int> v;

    while (!states.empty()) {
        v.push_back(states.top());
        states.pop();
    }

    vector<char> s;

    while (!symbols.empty()) {
        s.push_back(symbols.top());
        symbols.pop();
    }

    for (int i = v.size() - 1; i >= 0; i--) {
        cout << v[i];

        if (i > 0)
            cout << s[i - 1];
    }
}

void parse(string input) {
    input += '$';

    stack<int> states;
    stack<char> symbols;

    states.push(0);

    int i = 0;

    cout << "STACK\tINPUT\tACTION\n";

    while (true) {
        cout << "";
        printStack(states, symbols);
        cout << "\t" << input.substr(i) << "\t";

        int state = states.top();
        char c = input[i];

        if (action.find({state, c}) == action.end()) {
            cout << "ERROR\n";
            cout << "Result: REJECTED\n";
            return;
        }

        string act = action[{state, c}];

        if (act == "acc") {
            cout << "ACCEPT\n";
            cout << "Result: ACCEPTED\n";
            return;
        }

        if (act[0] == 's') {
            int next = stoi(act.substr(1));

            cout << "SHIFT " << next << "\n";

            symbols.push(c);
            states.push(next);
            i++;
        }
        else if (act[0] == 'r') {
            int p = stoi(act.substr(1));

            cout << "REDUCE " << lhs[p]
                 << "->" << (rhs[p] == "" ? "#" : rhs[p])
                 << "\n";

            for (int j = 0; j < rhs[p].size(); j++) {
                states.pop();
                symbols.pop();
            }

            char A = lhs[p];
            int next = goTo[{states.top(), A}];

            symbols.push(A);
            states.push(next);
        }
    }
}

int main() {
    string input;
    cin >> input;

    initialize();
    parse(input);

    return 0;
}
