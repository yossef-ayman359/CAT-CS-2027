#include "bits\stdc++.h"
// #include <algorithm>

#define endl '\n'
using namespace std;

vector<pair<int, int>> v;

int find(int idx);
void U(int f, int s);

int main() {
    int n, m;   cin >> n >> m;
    v.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        v[i] = {i, 1};
    }

    while (m--) {
        int x, y, root;  cin >> x;
        bool isRoot = true;

        while (x--) {
            cin >> y;
            if (isRoot) {
                root = y;
                isRoot = false;
                continue;
            }
            U(root, y);
        }
    }

    for (int i = 1; i <= n; ++i) {
        int target = find(i);
        cout << v[target].second << ' ';
    }
    return 0;
}

int find(int idx) {
    while (v[idx].first != idx)
        idx = v[idx].first;
    return idx;
}

void U(int f, int s) {
    int rootF       = find(f);
    int rootS       = find(s);

    if (rootF == rootS) return;

    if (v[rootF].second < v[rootS].second)
        swap(rootF, rootS);

    v[rootS].first      = rootF;
    v[rootF].second    += v[rootS].second;
}