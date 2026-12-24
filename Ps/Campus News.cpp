#include "bits\stdc++.h"
#include <algorithm>

#define endl '\n'

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    map<int, set<int>> mp;
    vector<int> end(n, 1);

    for (int i = 0; i < m; ++i) {
        int x;  cin >> x;
        int arr[x];
        for (int j = 0; j < x; ++j) {
            cin >> arr[j];
        }

        for (int z = 0; z < x; ++z) {
            for (int j = 0; j < x; ++j) {
                mp[arr[z]].insert(arr[j]);
            }
        }
    }

    for (auto& [std, conected] : mp) {
        int total = -1;
        for (auto i : conected) total = max(max(total, end[std]), (int) mp[i].size());
        end[std] = total;
    }

    for (int i = 1; i <= n; ++i)
        cout << end[i] << ' ';

    return 0;
}