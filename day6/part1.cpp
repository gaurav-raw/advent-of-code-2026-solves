#include <bits/stdc++.h>
#define fastio ios::sync_with_stdio(false); cin.tie(nullptr);
using namespace std;

unordered_map<int, unordered_set<int>> adj;

void cut_outside_layer() {
    unordered_set <int> set;
    vector<int> to_erase;
    for (auto& [key, value] : adj) {
        if (value.size() == 2 || value.size() == 3) {
            set.insert(key);
            to_erase.push_back(key);
        }
    }

    for (int i : to_erase) 
        adj.erase(i);

    for (auto& [key, value] : adj) 
        for (auto it = value.begin(); it != value.end();) {
            if (set.contains(*it))
                it = value.erase(it);
            else
                ++it;
        }
}

int main() {
    int key; char a; int value1;
    while (cin >> key >> a >> value1) {
        vector<int> adjacent = {value1};
        char c; int b;
        while (cin.get(c) && c != '\n') {
            cin >> b;
            adjacent.push_back(b);
        }
        if (!adj.contains(key)) {
            unordered_set<int> temp;
            adj[key] = temp;
        }

        for (int i : adjacent) {
            adj[key].insert(i);
            if (adj.contains(i)) {
                adj[i].insert(key);
            } else {
                unordered_set<int> temp1;
                adj[i] = temp1;
                adj[i].insert(key);
            }
        }
    }

    while (adj.size() != 9) {
        cut_outside_layer();
    }

    for (auto& [key, value] : adj) {
        if (value.size() == 4) { cout << "ANSWER IS: " << key << endl; break; }
    }

}