#include <bits/stdc++.h>
using namespace std;

int main() {
    string container; 
    string s;
    while(getline(cin, s)) 
        container.append(s);
    int ans = 0; 
    int bracket = 1;
    bool found = false;
    while (bracket < container.size()) {
        bool fail = false;
        string copi = container;
        int bnum = 1;
        while (true) {
            for (int i = 0; i < bracket; i++) {
                int check_i = bnum*bracket + i;
                if (check_i >= container.size()) {found = true; break;}
                if (copi[i] != copi[check_i]) {
                    if (copi[check_i] == '?') continue;
                    if (copi[i] == '?') copi[i] = copi[check_i];
                    else {fail = true; break;}
                }
            }
            if (found) break;
            if (fail) break;
            bnum++;
        }
        if (found) break;
        bracket++;
    }
    ans += bracket;
    std::cout << ans << endl;
}