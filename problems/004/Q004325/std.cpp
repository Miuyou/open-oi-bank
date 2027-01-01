#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> e[N];
int g[N], vis[N];
void build(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        for (int v : e[i])
            vis[g[v]] = i;
        while (vis[g[i]] == i)
            ++g[i];
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        e[u].push_back(v);
    }
    build(n);
    for (int i = 1; i <= n; ++i)
        cout << g[i] << (i == n ? '\n' : ' ');
}
