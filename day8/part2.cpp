#include <bits/stdc++.h>
using namespace std;
#define ll long long

string seed = "qwdbpkgr"; 

ll curr_series (ll index) { // spits out the number of elements in the series which was appended in the end, which this index is a part of 
    // n^2 + n <= index*2
    ll l = 0, r = 2e9;
    index -= seed.size();
    if (index < 1) return index;
    while (l < r) {
        long long mid = l + (r - l + 1) / 2;
        if (mid * (mid + 1) / 2 <= index) l = mid;
        else r = mid - 1;
    }
    ll result = ((l*(l+1))/2 == index) ? l : l + 1;
    // cout << "result ->" << result << endl;
    return result; 
} 


char get_last_appearance(ll index) {
    if (index <= seed.size()) return seed[index - 1];
    ll last_series = curr_series(index) - 1; 
    ll position = index - ((last_series*(last_series + 1))/2 + seed.size());
    ll next = (last_series + (last_series + 1)) - (position - 1);
    // cerr << index << " -> " << next << '\n';
    // std::this_thread::sleep_for(2s); 
    return get_last_appearance(next);
}

int main () {
    string seed, s;
    ll start_index = 100000000000000;
    ll password_length;
    getline(cin, s);
    seed = s.substr(s.find(':') + 2);
    getline(cin,s);
    start_index += stoi(s.substr(s.find(':') + 2));
    getline(cin,s);
    password_length = stoi(s.substr(s.find(':') + 2));
    string ans;
    ll step_no = 1;
    for (int i = 0; i < password_length; i++) {
        ans.push_back(get_last_appearance(start_index + i));
    }
    cout << "ANSWER IS: " << ans << endl;
}