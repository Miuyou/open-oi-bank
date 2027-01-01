#include <bits/stdc++.h>
using namespace std;
map<pair<int, int>, int> a;
int deg[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, x;
        cin >> u >> v >> x;
        a[{u, v}] = x;
    }
    int ans = 0;
    for (auto [p, x] : a)
    {
        auto [u, v] = p;
        if (u > v || !x)
            continue;
        auto it = a.find({v, u});
        if (it != a.end() && it->second == x)
        {
            ++deg[u];
            ++deg[v];
            ++ans;
        }
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << deg[i];
    }
}
