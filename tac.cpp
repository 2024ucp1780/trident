
#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

int precedence(char c) {
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return 0;
}

string infixToPostfix(string s) {
    stack<char> st;
    string post = "";

    for (char c : s) {
        if (isalnum(c)) {
            post += c;
        }
        else if (c == '(') {
            st.push(c);
        }
        else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                post += st.top();
                st.pop();
            }
            st.pop();
        }
        else {
            while (!st.empty() && precedence(st.top()) >= precedence(c)) {
                post += st.top();
                st.pop();
            }
            st.push(c);
        }
    }

    while (!st.empty()) {
        post += st.top();
        st.pop();
    }

    return post;
}

void generateTAC(string post, string lhs) {
    stack<string> st;
    int t = 1;

    for (char c : post) {
        if (isalnum(c)) {
            st.push(string(1, c));
        }
        else {
            string b = st.top();
            st.pop();

            string a = st.top();
            st.pop();

            string temp = "t" + to_string(t++);

            cout << temp << " = " << a << " " << c << " " << b << "\n";

            st.push(temp);
        }
    }

    cout << lhs << " = " << st.top() << "\n";
}

int main() {
    string s;
    cin >> s;

    int pos = s.find('=');

    string lhs = s.substr(0, pos);
    string expr = s.substr(pos + 1);

    string post = infixToPostfix(expr);

    cout << "Postfix: " << post << "\n";
    cout << "Three-Address Code:\n";

    generateTAC(post, lhs);

    return 0;
}
