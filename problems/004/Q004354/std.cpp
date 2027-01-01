#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Edge
{
    int v, w, id;
};
vector<Edge> e[N];
long long g[N], pos;
int cnt, id;
void dfs(int u, int p)
{
    for (auto [v, w, i] : e[u])
        if (v != p)
        {
            dfs(v, u);
            g[u] ^= g[v] + w;
        }
}
void find_cut(int u, int p, long long t)
{
    for (auto [v, w, i] : e[u])
        if (v != p)
        {
            long long b = t ^ g[u] ^ (g[v] + w);
            if (b < w)
            {
                ++cnt;
                if (!id || i < id)
                    id = i, pos = b + 1;
            }
            else
                find_cut(v, u, b - w);
        }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w, i});
        e[v].push_back({u, w, i});
    }
    dfs(1, 0);
    find_cut(1, 0, 0);
    cout << cnt << " " << id << " " << pos;
}
