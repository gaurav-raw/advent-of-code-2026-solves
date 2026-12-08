#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<string> forest; 
    string s;
    while(getline(cin, s)) 
        forest.push_back(s);
    
    int length = forest.size();
    int width = forest[1].size();

    int ans = 0; 

    for (int i = 0; i < length - 1; i++) 
        for (int j = 0; j < width - 1; j++) {
            if (forest[i][j] != '#') continue;
            for (int k = j + 1; k < width; k++) {
                int rot = 1;
                while (i + (k - j + rot) < length && rot <= j) {
                    int len = (k - j + 1 + rot);
                    if (forest[i + rot][k] == '#' && forest[i + len - 1][k - rot] == '#' && forest[i + len - 1 - rot][j - rot] == '#') ans++;
                    rot++;
                }
                if (forest[i][k] == '#') {
                    int diff = k - j;
                    if (length - i - 1 >= diff && forest[i + diff][j] == '#' && forest[i + diff][k] == '#') ans++;
                }
            }
        }
    
    cout << ans << endl;
}