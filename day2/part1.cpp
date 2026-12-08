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
    string s;
    cin >> s;
    char curr = 'r';
    int ans = 0;
    for (char c : s) {
        if (c == curr) ans += 6;
        else {
            int temp = mp[c] - mp[curr];
            if (temp > 0) ans += temp;
            else ans += (mp[c] + 6) - mp[curr];
        }
        curr = c;
    }
    cout << ans << endl;
}