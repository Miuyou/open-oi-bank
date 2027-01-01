#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> g[N];
int r[N], cnt[N], tot;
void add(int u, int d)
{
    if (!cnt[u])
        ++tot;
    cnt[u] += d;
    if (!cnt[u])
        --tot;
}
void move(int u, int d)
{
    add(u, d);
    for (int v : g[u])
        add(v, d);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        r[i] = n;
    while (m--)
    {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
        if (u > v)
            swap(u, v);
        r[u] = min(r[u], v - 1);
    }
    for (int i = n - 1; i >= 1; --i)
        r[i] = min(r[i], r[i + 1]);
    int ans = 0, j = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (j < r[i])
            move(++j, 1);
        if (tot == n)
            ++ans;
        move(i, -1);
    }
    cout << ans;
}
