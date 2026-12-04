
#include <iostream>
#include <string>
using namespace std;

string symbols = "+*()i$";

char table[6][6] = {
    {'>', '<', '<', '>', '<', '>'},
    {'>', '>', '<', '>', '<', '>'},
    {'<', '<', '<', '=', '<', ' '},
    {'>', '>', ' ', '>', ' ', '>'},
    {'>', '>', ' ', '>', ' ', '>'},
    {'<', '<', '<', ' ', '<', 'A'}
};

// Get precedence relation
char getRelation(char a, char b) {
int x = symbols.find(a);
int y = symbols.find(b);

if (x == -1 || y == -1)
        return ' ';

return table[x][y];
}

// Find topmost terminal
char topTerminal(string st) {
    for (int i = st.size() - 1; i >= 0; i--) {
        if (st[i] != 'E')
            return st[i];
    }
    return ' ';
}

// Perform reduction
bool reduce(string &st, string &action) {

    int n = st.size();

    if (n >= 3 && st.substr(n-3) == "E+E") {
        st.erase(n-3, 3);
        st += "E";
        action = "Reduce E->E+E";
    }
    else if (n >= 3 && st.substr(n-3) == "E*E") {
        st.erase(n-3, 3);
        st += "E";
        action = "Reduce E->E*E";
    }
    else if (n >= 3 && st.substr(n-3) == "(E)") {
        st.erase(n-3, 3);
        st += "E";
        action = "Reduce E->(E)";
    }
    else if (n >= 2 && st.back() == 'i') {
        st.back() = 'E';
        action = "Reduce E->i";
    }
    else {
        return false;
    }

    return true;
}

// Main parsing function
void parse(string input) {
    input += "$";

    string st = "$";
    int i = 0;
    bool accepted = false;

    cout << "STACK\tINPUT\tACTION\n";

    while (true) {
        char a = topTerminal(st);
        char b = input[i];

        char r = getRelation(a, b);
        string action;

        if (r == 'A' && st == "$E" && b == '$') {
            action = "ACCEPT";
            accepted = true;
        }
        else if (r == '<' || r == '=') {
            st += b;
            i++;
            action = "Shift " + string(1, b);
        }
        else if (r == '>') {
            if (!reduce(st, action))
                break;
        }
        else {
            break;
        }

        cout << st << "\t" << input.substr(i)
             << "\t" << action << "\n";

        if (accepted)
            break;
    }

    if (accepted)
        cout << "Result: ACCEPTED";
    else
        cout << "Result: REJECTED";
}

int main() {
    string input;
    cin >> input;

    parse(input);

    return 0;
}
