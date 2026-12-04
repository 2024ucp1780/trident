
#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <sstream>
using namespace std;

vector<string> s;
vector<int> leaders;
map<int,int> block;

// Check whether statement contains goto
bool isJump(int i) {
    return s[i].find("goto") != string::npos;
}

// Get jump target
int getTarget(int i) {
    stringstream ss(s[i]);
    string word, last;

    while (ss >> word)
        last = word;

    return stoi(last);
}

// Find leaders
void findLeaders(int n) {
    set<int> L;
    L.insert(1);

    for (int i = 1; i <= n; i++) {
        if (isJump(i)) {
            int target = getTarget(i);
            L.insert(target);

            if (i + 1 <= n)
                L.insert(i + 1);
        }
    }

    for (int x : L)
        leaders.push_back(x);
}

// Create and print basic blocks
void makeBlocks(int n) {
    cout << "Leaders:";
    for (int x : leaders)
        cout << " " << x;

    cout << "\n\nBasic Blocks:\n";

    for (int i = 0; i < leaders.size(); i++) {
        int start = leaders[i];
        int end = (i == leaders.size()-1)
                    ? n : leaders[i+1]-1;

        cout << "B" << i+1 << ": statements "
             << start << " to " << end << "\n";

        for (int j = start; j <= end; j++) {
            block[j] = i+1;
            cout << "    " << j << ": " << s[j] << "\n";
        }
    }
}

// Print control flow graph
void printCFG(int n) {
    cout << "\nControl Flow Graph:\n";

    for (int i = 0; i < leaders.size(); i++) {
        int start = leaders[i];
        int end = (i == leaders.size()-1)
                    ? n : leaders[i+1]-1;

        set<int> next;
        
        if (isJump(end)) {
            int target = getTarget(end);
            next.insert(block[target]);

            // Conditional goto has fall-through
            if (s[end].find("if") == 0 && i+1 < leaders.size())
                next.insert(i+2);
        }
        else if (i+1 < leaders.size()) {
            next.insert(i+2);
        }

        cout << "B" << i+1 << " -> ";

        if (next.empty())
            cout << "none";

        for (int x : next)
            cout << "B" << x << " ";

        cout << "\n";
    }
}

int main() {
    int n;
    cin >> n;
    cin.ignore();

    s.resize(n+1);

    for (int i = 1; i <= n; i++)
        getline(cin, s[i]);

    findLeaders(n);
    makeBlocks(n);
    printCFG(n);

    return 0;
}
