#include <bits/stdc++.h>
#define ll long long
using namespace std;

vector<string> box;
ll final_time = 0;
ll ans = 0;

unordered_map<char, int> time_to_print = {
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13},
};

char eval(int num) {
    switch (num) {
        case 11:
        return 'L';
        break;
        case 110:
        return 'J';
        break;
        case 1100:
        return '7';
        break;
        case 1001:
        return 'F';
        break;
        case 1010:
        return '-';
        break;
        case 101:
        return '|';
        break;
        default:
        return '.';
    }
}

char determine_state(int i, int j) {
    vector<int> state = {-1,-1,-1,-1}; // top, right, down, left;  1-> blocked, 0 -> unknown/dont care
    if (i == 0 || ((box[i - 1][j] != '.') && (box[i - 1][j] != '|') && (box[i - 1][j] != 'F') && (box[i - 1][j] != '7'))) state[0] = 1;
    if (j+1 == box[0].size() || ((box[i][j+1] != '.') && (box[i][j+1] != '-') && (box[i][j+1] != '7') && (box[i][j+1] != 'J'))) state[1] = 1;
    if (i + 1 == box.size() || ((box[i+1][j] != '.') && (box[i+1][j] != '|') && (box[i+1][j] != 'J') && (box[i+1][j] != 'L'))) state[2] = 1;
    if (j == 0 || ((box[i][j-1] != '.') && (box[i][j-1] != '-') && (box[i][j-1] != 'F') && (box[i][j-1] != 'L'))) state[3] = 1;
    
    // checking if surroundings are opened instead
    if (i != 0 && ((box[i - 1][j] == '|') || (box[i - 1][j] == 'F') || (box[i - 1][j] == '7'))) state[0] = 0;
    if (j+1 != box[0].size() && ((box[i][j+1] == '-') || (box[i][j+1] == '7') || (box[i][j+1] == 'J'))) state[1] = 0;
    if (i + 1 != box.size() && ((box[i+1][j] == '|') || (box[i+1][j] == 'J') || (box[i+1][j] == 'L'))) state[2] = 0;
    if (j != 0 && ((box[i][j-1] == '-') || (box[i][j-1] == 'F') || (box[i][j-1] == 'L'))) state[3] = 0;

    int o = 0, c = 0;
    for (int &i : state) {
        if (i == 1) c++;
        else if (i == 0) o++;
        else continue;
    }
    for (int &i : state) {
        if (i == -1) {
            if (o > c) i = 1;
            else i = 0;
        }
    }
    int num = 1000;
    int evaluation = 0;
    for (int i = 0; i <= 3; i++) {
        evaluation += num*state[i];
        num /= 10;
    }
    return eval(evaluation);
}

ll evaluate_time(char a, int i, int j) {
    return time_to_print[a]*(1 + 1LL*(i + 1000*j));
}

void operation() {
    for (int i = 0; i < box.size(); i++) {
        for (int j = 0; j < box[0].size(); j++) {
            if (box[i][j] != '.') continue;
            box[i][j] = determine_state(i, j);
            if (box[i][j] != '.') ans += evaluate_time(box[i][j], i, j);
        }
    }
}

void deduce() {
    for (int i = 0; i < box.size(); i++) {
        for (int j = 0; j < box[0].size(); j++) {
            if (box[i][j] == '.' || box[i][j] == '#') continue;
            final_time += evaluate_time(box[i][j], i, j);
        }
    }
}

int main() {
    string s;
    while (getline(cin, s)) box.push_back(s);
    while (true) {
        ll temp = ans;
        operation();
        if (ans == temp) break;
    }
    deduce();
    cout << final_time << endl;
}