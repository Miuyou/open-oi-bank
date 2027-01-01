#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, a[N], dfn[N], low[N], st[N], top, tot, c[N], cnt;
vector<int> v[N];
void dfs(int x)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!c[y])
            low[x] = min(low[x], dfn[y]);
    }
    if (low[x] != dfn[x])
        return;
    ++cnt;
    while (1)
    {
        int y = st[top--];
        c[y] = cnt;
        if (y == x)
            break;
    }
}
void read()
{
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
    }
    for (int i = 1; i <= n; ++i)
        if (!dfn[i])
            dfs(i);
}

int w[N], s[N];
bool in[N];
int main()
{
    cin >> n >> m;
    read();
    fill(w + 1, w + cnt + 1, INT_MAX);
    for (int x = 1; x <= n; ++x)
    {
        int i = c[x];
        if (a[x] < w[i])
        {
            w[i] = a[x];
            s[i] = 0;
        }
        if (a[x] == w[i])
            ++s[i];
        for (int y : v[x])
            if (c[y] != i)
                in[c[y]] = 1;
    }
    long long ans = 0, ways = 1;
    for (int i = 1; i <= cnt; ++i)
        if (!in[i])
        {
            ans += w[i];
            ways = ways * s[i] % 998244353;
        }
    cout << ans << " " << ways;
}
