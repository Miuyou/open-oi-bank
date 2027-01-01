#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n, vector<int>(m));
    for (auto &row : a)
    {
        for (int &x : row)
            cin >> x;
        auto b = row;
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());
        for (int &x : row)
            x = lower_bound(b.begin(), b.end(), x) - b.begin() + 1;
    }
    sort(a.begin(), a.end());
    int c = unique(a.begin(), a.end()) - a.begin();
    int b = 0;
    while ((1 << b) < c)
        ++b;
    cout << b;
}
