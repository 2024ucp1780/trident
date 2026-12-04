#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    string s;
    cout << "Enter expression (e.g., a+b*c): ";
    cin >> s;

    vector<string> tac, op, a1, a2, res;
    int temp = 1;

    for (int i = 0; i < (int)s.size(); i++) {
        if (i + 2 < s.size() && s[i + 1] == '*' || 
            i + 2 < s.size() && s[i + 1] == '/') {
            string t = "t" + to_string(temp++);
            tac.push_back(t + " = " + s[i] + " " + s[i+1] + " " + s[i+2]);
            op.push_back(string(1, s[i+1]));
            a1.push_back(string(1, s[i]));
            a2.push_back(string(1, s[i+2]));
            res.push_back(t);
            s.replace(i, 3, t);
            i = -1;
        }
    }

    for (int i = 0; i + 2 < s.size(); i++) {
        if (s[i+1] == '+' || s[i+1] == '-') {
            string t = "t" + to_string(temp++);
            tac.push_back(t + " = " + s[i] + " " + s[i+1] + " " + s[i+2]);
            op.push_back(string(1, s[i+1]));
            a1.push_back(string(1, s[i]));
            a2.push_back(string(1, s[i+2]));
            res.push_back(t);
            s.replace(i, 3, t);
            i = -1;
        }
    }

    cout << "\nThree Address Code:\n";
    for (auto &x : tac) cout << x << '\n';

    cout << "\nQuadruples:\nIndex\tOp\tArg1\tArg2\tResult\n";
    for (int i = 0; i < op.size(); i++)
        cout << i << '\t' << op[i] << '\t' << a1[i] << '\t'
             << a2[i] << '\t' << res[i] << '\n';

    cout << "\nTriples:\nIndex\tOp\tArg1\tArg2\n";
    for (int i = 0; i < op.size(); i++)
        cout << i << '\t' << op[i] << '\t' << a1[i] << '\t' << a2[i] << '\n';

    cout << "\nIndirect Triples:\nPointer\tTriple Index\n";
    for (int i = 0; i < op.size(); i++)
        cout << i << '\t' << i << '\n';

    cout << "\nIntermediate code generated successfully.\n";
    return 0;
}
