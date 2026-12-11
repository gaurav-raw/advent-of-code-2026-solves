#include <bits/stdc++.h>
#define ll long long
using namespace std;

ll accumulator = 2026;

vector<string> tokenize(string &s) {
    vector<string> tokens;
    stringstream ss(s);
    string token;

    while (getline(ss, token, ' ')) 
        if (!token.empty()) tokens.push_back(token);
    
    return tokens;
}

void operate(char symbol, ll X) {
    if (symbol == '+') accumulator += X;
    else accumulator = X - accumulator;
}

bool check(char symbol, ll Y) { 
    if (symbol == '<' && accumulator < Y) return true;
    else if (symbol == '>' && accumulator > Y) return true;
    return false;
}

int main () {
    string s;
    while (getline(cin, s)) {
        vector<string> tokens = tokenize(s);
        if (tokens.size() == 5) {
            if (tokens[3][0] == '+') operate('+', stoll(tokens[4]));
            else operate('-', stoll(tokens[2]));
        } else {
            if (check(tokens[7][0], stoll(tokens[8]))) {
                if (tokens[3][0] == '+') operate('+', stoll(tokens[4]));
                else operate('-', stoll(tokens[2]));
            }
        }
    }
    cout << "ANSWER IS:  " << accumulator;
}