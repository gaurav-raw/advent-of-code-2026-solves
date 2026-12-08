#include <bits/stdc++.h>
using namespace std;

int main() {
    unordered_map<char, int> mp = {
      {'r', 1},
      {'o', 2},
      {'y', 3},
      {'g', 4},
      {'b', 5},
      {'v', 6},
    };
    string pp2 = "roygbv";
    vector<int> pp(6, 0); // oygbvr
    string s;
    cin >> s;
    int ans = 0;
    for (char c : s) 
        pp[(mp[c] + 4)%6]++;
    
    int curr = 6;
    for (int i = 5; i >= 0; i--) {
        if (pp[i]) {ans += (curr + 6*(pp[i] - 1)); curr = 5; } 
        else curr -= 1;
    }
    cout << ans << endl;
}