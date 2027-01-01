#include <bits/stdc++.h>
using namespace std;
int n, p[15], ans;
bool ban[15][15], used[15];
void dfs(int i)
{
    if (i > n)
    {
        if (ban[p[n]][1])
            return;
        if (n <= 2 || p[2] < p[n])
            ans++;
        return;
    }
    for (int j = 2; j <= n; ++j)
    {
        if (used[j] || ban[p[i - 1]][j])
            continue;
        p[i] = j;
        used[j] = true;
        dfs(i + 1);
        used[j] = false;
    }
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        cin >> u >> v;
        ban[u][v] = ban[v][u] = true;
    }
    p[1] = 1;
    dfs(2);
    cout << ans;
}
