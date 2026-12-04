
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <set>
#include <algorithm>
using namespace std;

// Sample input is embedded here
vector<string> code = {
    "a = 10",
    "b = 20",
    "if a < b goto 5",
    "c = a + b",
    "goto 6",
    "c = a - b"
};

// Extract jump target safely
int getTarget(string s) {
    size_t pos = s.find("goto");
    if (pos == string::npos)
        return -1;

    stringstream ss(s.substr(pos + 4));
    int target;
    if (ss >> target)
        return target;

    return -1;
}

// Identify leaders
vector<int> identifyLeaders() {
    int n = code.size();
    set<int> leaders = {0};

    for (int i = 0; i < n; i++) {
        if (code[i].find("goto") != string::npos) {
            int target = getTarget(code[i]);

            if (i + 1 < n)
                leaders.insert(i + 1);

            if (target >= 1 && target <= n)
                leaders.insert(target - 1);
        }
    }

    return vector<int>(leaders.begin(), leaders.end());
}

// Construct basic blocks
vector<vector<int>> constructBlocks(vector<int>& leaders) {
    vector<vector<int>> blocks;
    int n = code.size();

    for (int i = 0; i < leaders.size(); i++) {
        int start = leaders[i];
        int end = (i + 1 < leaders.size())
                      ? leaders[i + 1] : n;

        vector<int> block;
        for (int j = start; j < end; j++)
            block.push_back(j);

        blocks.push_back(block);
    }

    return blocks;
}

// Display basic blocks
void displayBlocks(vector<vector<int>>& blocks) {
    cout << "\nBasic Blocks:\n";

    for (int i = 0; i < blocks.size(); i++) {
        cout << "B" << i + 1 << ":\n";

        for (int j : blocks[i])
            cout << "  " << j + 1 << ". "
                 << code[j] << '\n';
    }
}

// Generate control flow graph
void generateCFG(vector<vector<int>>& blocks) {
    cout << "\nControl Flow Graph:\n";

    for (int i = 0; i < blocks.size(); i++) {
        int last = blocks[i].back();
        string s = code[last];

        if (s.find("goto") != string::npos) {
            int target = getTarget(s);

            for (int j = 0; j < blocks.size(); j++) {
                if (blocks[j][0] == target - 1)
                    cout << "B" << i + 1
                         << " -> B" << j + 1 << '\n';
            }

            // Conditional branch also has fall-through
            if (s.find("if") != string::npos &&
                i + 1 < blocks.size()) {
                cout << "B" << i + 1
                     << " -> B" << i + 2 << '\n';
            }
        }
        else if (i + 1 < blocks.size()) {
            cout << "B" << i + 1
                 << " -> B" << i + 2 << '\n';
        }
    }
}

int main() {
    cout << "Input Instructions:\n";

    for (int i = 0; i < code.size(); i++)
        cout << i + 1 << ". " << code[i] << '\n';

    vector<int> leaders = identifyLeaders();
    vector<vector<int>> blocks = constructBlocks(leaders);

    displayBlocks(blocks);
    generateCFG(blocks);

    cout << "\nCFG generated successfully.\n";

    return 0;
}

