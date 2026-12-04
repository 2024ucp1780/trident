
#include <bits/stdc++.h>
using namespace std;

struct Node {
    string op, left, right;
    vector<string> vars;
};

vector<Node> dag;

// Find common expression
int findNode(string op, string l, string r) {
    for (int i = 0; i < dag.size(); i++)
        if (dag[i].op == op && dag[i].left == l && dag[i].right == r)
            return i;
    return -1;
}

// Construct DAG
void constructDAG(string dest, string a, string op, string b) {
    int id = findNode(op, a, b);

    if (id != -1)
        dag[id].vars.push_back(dest);
    else
        dag.push_back({op, a, b, {dest}});
}

// Display DAG
void displayDAG() {
    cout << "\nDAG Representation:\n";
    for (auto &n : dag) {
        cout << n.vars[0] << " = (" << n.left << " "
             << n.op << " " << n.right << ") [";

        for (auto &v : n.vars) cout << v << " ";
        cout << "]\n";
    }
}

// Generate optimized code
void generateCode() {
    cout << "\nOptimized Code:\n";
    for (auto &n : dag) {
        cout << n.vars[0] << " = " << n.left << " "
             << n.op << " " << n.right << "\n";

        for (int i = 1; i < n.vars.size(); i++)
            cout << n.vars[i] << " = " << n.vars[0] << "\n";
    }
}

int main() {
    // Basic block expressions
    constructDAG("t1", "a", "+", "b");
    constructDAG("t2", "c", "*", "d");
    constructDAG("t3", "a", "+", "b");
    constructDAG("t4", "t1", "+", "e");

    displayDAG();
    generateCode();

    cout << "\nDAG optimization completed successfully.\n";
    return 0;
}
