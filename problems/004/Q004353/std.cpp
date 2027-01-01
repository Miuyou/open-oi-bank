#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int g[N], ans, mn = N;
vector<pair<int, int>> e[N];
void dfs(int x, int p)
{
    for (auto [y, i] : e[x])
        if (y != p)
        {
            dfs(y, x);
            g[x] ^= g[y] + 1;
        }
}
void walk(int x, int p, int s)
{
    for (auto [y, i] : e[x])
        if (y != p)
        {
            int h = s ^ (g[y] + 1);
            if (h == g[y])
            {
                ++ans;
                mn = min(mn, i);
            }
            walk(y, x, g[y] ^ (h + 1));
        }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back({v, i});
        e[v].push_back({u, i});
    }
    dfs(1, 0);
    walk(1, 0, g[1]);
    cout << ans << " " << (ans ? mn : 0);
}
