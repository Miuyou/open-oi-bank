#include <bits/stdc++.h>
using namespace std;
struct Edge
{
    int v, c, d;
};
vector<Edge> e[200010];
long long f[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, c, d;
        cin >> u >> v >> c >> d;
        e[u].push_back({v, c, d});
    }
    for (int u = n - 1; u >= 1; --u)
    {
        f[u] = LLONG_MAX;
        for (auto [v, c, d] : e[u])
            f[u] = min(f[u], 1LL * c * d + f[v]);
    }
    cout << f[1];
}
