#include <bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;

int n, pos[N];
string s, t[N];

struct Node {
    int nxt[26];
    int link;
    int cnt;

    Node() {
        fill(nxt, nxt + 26, -1);
        link = 0;
        cnt = 0;
    }
};

vector < Node > trie(1);
vector < int > ending;
vector < int > bfsOrder;

void add(string t) {
    int cur = 0;
    for (int i = 0; i < t.size(); i++) {
        if (trie[cur].nxt[t[i] - 'a'] == -1) {
            trie[cur].nxt[t[i] - 'a'] = (int)trie.size();
            trie.emplace_back();
        }
        cur = trie[cur].nxt[t[i] - 'a'];
    }
    ending.push_back(cur);
}

void build_aho() {
    queue < int > qu;

    for (int i = 0; i < 26; i++) {
        int u = trie[0].nxt[i];
        if (u == -1) {
            trie[0].nxt[i] = 0;
        }
        else {
            trie[u].link = 0;
            qu.push(u);
        }
    }

    while (qu.size()) {
        int v = qu.front();
        qu.pop();
        bfsOrder.push_back(v);
        for (int i = 0; i < 26; i++) {
            int u = trie[v].nxt[i];
            if (u == -1) {
                trie[v].nxt[i] = trie[trie[v].link].nxt[i];
            }
            else {
                trie[u].link = trie[trie[v].link].nxt[i];
                qu.push(u);
            }
        }
    }
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    #define task "test"
    if(fopen(task ".inp", "r")) {
        freopen(task ".inp", "r", stdin);
        freopen(task ".out", "w", stdout);
    }
    cin >> s >> n;
    for (int i = 1; i <= n; i++) {
        cin >> t[i];
        add(t[i]);
    }
    build_aho();
    fill(pos, pos + 500005, 1e9);
    int cur = 0;
    for (int i = 0; i < s.size(); i++) {
        cur = trie[cur].nxt[s[i] - 'a'];
        pos[cur] = min(pos[cur], i);
        trie[cur].cnt++;
    }
    for (int i = bfsOrder.size() - 1; i >= 0; i--) {
        int u = bfsOrder[i];
        trie[trie[u].link].cnt += trie[u].cnt;
        pos[trie[u].link] = min(pos[trie[u].link], pos[u]);
    }
    for (int i = 1; i <= n; i++) {
        if (pos[ending[i - 1]] == 1e9) {
            cout << -1 << "\n";
            continue;
        }
        cout << pos[ending[i - 1]] -(int)t[i].size() + 2 << "\n";
    }
}
