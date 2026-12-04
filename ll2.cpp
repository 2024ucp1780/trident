
#include <iostream>
#include <stack>
#include <string>
using namespace std;

void printStack(stack<char> st) {
    string s = "";
    while (!st.empty()) {
        s += st.top();
        st.pop();
    }
    cout << s;
}

string getProduction(char x, char y) {
    if (x == 'E' && (y == 'i' || y == '(')) return "TR";
    if (x == 'R' && y == '+') return "+TR";
    if (x == 'R' && (y == ')' || y == '$')) return "#";
    if (x == 'T' && (y == 'i' || y == '(')) return "FY";
    if (x == 'Y' && y == '*') return "*FY";
    if (x == 'Y' && (y == '+' || y == ')' || y == '$')) return "#";
    if (x == 'F' && y == 'i') return "i";
    if (x == 'F' && y == '(') return "(E";

    return "";
}

void parse(string s) {
    s += '$';

    stack<char> st;
    st.push('$');
    st.push('E');

    int i = 0;

    cout << "STACK          INPUT          ACTION\n";

    while (!st.empty()) {
        cout << "";
        printStack(st);
        cout << "          " << s.substr(i) << "          ";

        char x = st.top();
        char y = s[i];

        if (x == y) {
            st.pop();
            i++;

            if (x == '$') {
                cout << "ACCEPT\n";
                cout << "Result: ACCEPTED\n";
                return;
            }

            cout << "match " << x << "\n";
        }
        else {
            string p = getProduction(x, y);

            if (p == "") {
                cout << "ERROR\n";
                cout << "Result: REJECTED\n";
                return;
            }

            st.pop();

            if (p != "#") {
                if (x == 'F' && y == '(')
                    st.push(')');

                for (int j = p.size() - 1; j >= 0; j--)
                    st.push(p[j]);
            }

            cout << x << "->" << p << "\n";
        }
    }
}

int main() {
    string s;
    cin >> s;

    parse(s);

    return 0;
}
