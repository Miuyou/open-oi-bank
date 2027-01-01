#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int g[N];
vector<int> e[N];
void dfs(int u, int p)
{
    for (int v : e[u])
        if (v != p)
        {
            dfs(v, u);
            g[u] ^= g[v] + 1;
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
        e[u].push_back(v);
        e[v].push_back(u);
    }
    dfs(1, 0);
    cout << g[1];
}
