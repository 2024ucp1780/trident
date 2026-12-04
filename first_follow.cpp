#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>

using namespace std;

using Grammar = map<string, vector<vector<string>>>;
using Sets = map<string, set<string>>;

Sets computeFirst(const Grammar& g, const set<string>& terms) {
    Sets first;
    for (const auto& t : terms) first[t] = {t}; // Initialize terminals
    
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& [nt, prods] : g) {
            for (const auto& prod : prods) {
                size_t sz = first[nt].size();
                bool eps = true;
                for (const auto& sym : prod) {
                    auto& f = first[sym]; // FIRST(sym)
                    for (const auto& x : f) if (x != "#") first[nt].insert(x); // Add all non-# 
                    if (!f.count("#")) { eps = false; break; } // Stop if sym doesn't derive epsilon
                }
                if (eps) first[nt].insert("#");
                if (first[nt].size() > sz) changed = true;
            }
        }
    }
    return first;
}

Sets computeFollow(const Grammar& g, string start, const Sets& first) {
    Sets follow;
    follow[start].insert("$");

    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& [nt, prods] : g) {
            for (const auto& prod : prods) {
                for (size_t i = 0; i < prod.size(); ++i) {
                    if (!g.count(prod[i])) continue; // Compute only for non-terminals
                    
                    size_t sz = follow[prod[i]].size();
                    bool eps = true;

                    for (size_t j = i + 1; j < prod.size(); ++j) {
                        auto nf = first.count(prod[j]) ? first.at(prod[j]) : set<string>{prod[j]};
                        for (const auto& x : nf) if (x != "#") follow[prod[i]].insert(x);
                        if (!nf.count("#")) { eps = false; break; }
                    }
                    // If everything after was epsilon (or nothing after), add FOLLOW(nt)
                    if (eps) follow[prod[i]].insert(follow[nt].begin(), follow[nt].end());
                    
                    if (follow[prod[i]].size() > sz) changed = true;
                }
            }
        }
    }
    return follow;
}

int main() {
    Grammar g = {
        {"E", {{"T", "E'"}}},
        {"E'", {{"+", "T", "E'"}, {"#"}}},
        {"T", {{"F", "T'"}}},
        {"T'", {{"*", "F", "T'"}, {"#"}}},
        {"F", {{"(", "E", ")"}, {"id"}}}
    };
    
    // Compute
    Sets first = computeFirst(g, {"+", "*", "(", ")", "id", "#"});
    Sets follow = computeFollow(g, "E", first);

    // Display
    cout << "FIRST SETS:\n";
    for (const auto& [nt, _] : g) {
        cout << "FIRST(" << nt << ") = { ";
        for (const auto& x : first[nt]) cout << x << " ";
        cout << "}\n";
    }

    cout << "\nFOLLOW SETS:\n";
    for (const auto& [nt, _] : g) {
        cout << "FOLLOW(" << nt << ") = { ";
        for (const auto& x : follow[nt]) cout << x << " ";
        cout << "}\n";
    }
}