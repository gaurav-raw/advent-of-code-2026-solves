// ABSOLUTE TERRIBLE CODE (the process was killed before i could find the answer with this)

#include <bits/stdc++.h>
#define ll long long
using namespace std;

unordered_set<ll> possibilities = {2026};

vector<string> tokenize(string &s) {
    vector<string> tokens;
    stringstream ss(s);
    string token;

    while (getline(ss, token, ' ')) 
        if (!token.empty()) tokens.push_back(token);
    
    return tokens;
}

ll operate(ll current, vector<string> operation) {
    if (operation[3][0] == '+') return current - stoll(operation[4]);
    return stoll(operation[2]) - current;
}

void transform(vector<string>& operation) { // when equation is like 
    unordered_set<ll> copi;
    for (auto &i : possibilities) {
        copi.insert(operate(i, operation));
    }
    possibilities = move(copi);
}

bool check(ll current, vector<string> operation) { 
    if (operation[7][0] == '<' && current < stoll(operation[8])) return true;
    else if (operation[7][0] == '>' && current > stoll(operation[8])) return true;
    return false;
}

void pass_filter(vector<string> operation) {
    unordered_set<ll> copi;
    for (auto &i : possibilities) {
        ll result = operate(i, operation);
        if (check(result, operation)) {
            copi.insert(result);
        }
        if (!check(i, operation)) {
            copi.insert(i);
        }
    }
    possibilities = move(copi);
}

int main () {
    string s;
    vector< vector<string>> operations;
    while (getline(cin, s)) {
        vector<string> tokens = tokenize(s);
        operations.push_back(tokens);
    }
    reverse(operations.begin(), operations.end());

    for (auto operation : operations) { // each operation consists of tokens (a vector of strings);
        if (operation.size() == 5) transform(operation); 
        else pass_filter(operation);
        cerr << possibilities.size() << '\n';
    }

    cout << "ANSWER IS:  " << possibilities.size() << endl;
}