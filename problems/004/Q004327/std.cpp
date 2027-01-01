#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int g[N], cnt[N], v[N], ans[N];
vector<int> e[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u;
        cin >> u >> v[i];
        e[u].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j : e[i])
            ++cnt[g[v[j]]];
        while (cnt[g[i]])
            ++g[i];
        for (int j : e[i])
        {
            int x = g[v[j]];
            ans[j] = cnt[x] == 1 ? min(x, g[i]) : g[i];
        }
        for (int j : e[i])
            cnt[g[v[j]]] = 0;
    }
    for (int i = 1; i <= m; ++i)
        cout << ans[i] << "\n";
}
