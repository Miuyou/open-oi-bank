#include <bits/stdc++.h>
using namespace std;
const int N = 510;
vector<int> g[N];
bool a[N][N];
int other(int x)
{
    return x % 2 ? x + 1 : x - 1;
}
void dfs(int s, int u)
{
    a[s][u] = true;
    for (int v : g[u])
        if (!a[s][v])
            dfs(s, v);
}
int main()
{
    int n, m;
    cin >> n >> m;
    n *= 2;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(other(v));
        g[v].push_back(other(u));
    }
    for (int i = 1; i <= n; ++i)
        dfs(i, i);
    for (int i = 1; i <= n; ++i)
    {
        int j = other(i);
        if (a[i][j] && a[j][i])
        {
            cout << -1;
            return 0;
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            if (!a[i][other(i)] && !a[j][other(j)] && !a[i][other(j)])
                ++ans;
        }
    }
    cout << ans;
}
