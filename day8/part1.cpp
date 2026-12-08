#include <bits/stdc++.h>
using namespace std;


void extend(string &s, int step_no) {
    string to_add = s.substr(step_no - 1, step_no);
    for (int i = 0; i < to_add.size()/2; i++) {
        int last = to_add.size() - 1 - i;
        char temp = to_add[last];
        to_add[last] = to_add[i];
        to_add[i] = temp;
    }
    s.append(to_add);
}

int main () {

    string seed, s;
    int start_index;
    int password_length;
    getline(cin, s);
    seed = s.substr(s.find(':') + 2);
    getline(cin,s);
    start_index = stoi(s.substr(s.find(':') + 2));
    getline(cin,s);
    password_length = stoi(s.substr(s.find(':') + 2));

    int step_no = 1;
    while (seed.size() < start_index + password_length - 1) {
        extend(seed, step_no);
        step_no++;
    }
    string password = seed.substr(start_index - 1, password_length);
    cout << "ANSWER IS: " << password << endl;
}