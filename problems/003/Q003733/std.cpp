#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
long long a[N];
bool vis[N];
void dfs(int x)
{
    vis[x] = true;
    for (int y : v[x])
    {
        if (!vis[y])
            dfs(y);
    }
}
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    bool ok = true;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c, f;
        scanf("%d%d%d%d", &x, &y, &c, &f);
        if (f > c)
            ok = false;
        a[x] += f;
        a[y] -= f;
        if (f < c)
            v[x].push_back(y);
        if (f > 0)
            v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i != s && i != t && a[i])
            ok = false;
    }
    if (!ok || a[s] < 0 || a[s] + a[t] != 0)
    {
        cout << "INVALID";
        return 0;
    }
    dfs(s);
    cout << a[s] << " " << (vis[t] ? "MORE" : "MAX");
}
