#include <bits/stdc++.h>
using namespace std;

int main()
{
    int n, m, q;
    long long t;
    cin >> n >> m >> t >> q;
    vector<int> x(n + 1), a;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 0, u, v, d; i < m; ++i)
    {
        cin >> u >> v >> d;
        a.push_back(x[u]);
        a.push_back(x[v]);
    }
    sort(a.begin(), a.end());
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        auto it = lower_bound(a.begin(), a.end(), l);
        cout << upper_bound(a.begin(), a.end(), r) - it << '\n';
    }
}
