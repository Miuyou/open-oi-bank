#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int P = 1000000007;
int n, m, q, l, r, f[N], id[N], len[N], tr[N * 2], ans[N];
list<int> a[N];
tuple<int, int, int> e[N];
pair<int, int> ask[N];

void change(int i, int x)
{
    i += n - 1;
    tr[i] = x;
    for (i /= 2; i; i /= 2)
        tr[i] = 1LL * tr[i * 2] * tr[i * 2 + 1] % P;
}

void join(int i)
{
    int x = i - len[i] + 1, y = i + len[i + 1];
    len[x] = len[y] = y - x + 1;
    change(x, f[len[x]]);
    change(i + 1, 1);
}

void link(int x, int y)
{
    if (x == y)
        return;
    if (a[x].size() > a[y].size())
        swap(x, y);
    for (int u : a[x])
    {
        if (id[u - 1] == y)
            join(u - 1);
        if (id[u + 1] == y)
            join(u);
    }
    for (int u : a[x])
        id[u] = y;
    a[y].splice(a[y].end(), a[x]);
}

int main()
{
    cin >> n >> m >> q >> l >> r;
    f[0] = 1;
    int s = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (i >= l)
            s += f[i - l];
        if (i > r)
            s -= f[i - r - 1];
        if (s < 0)
            s += P;
        if (s >= P)
            s -= P;
        f[i] = s;
        id[i] = i;
        len[i] = 1;
        a[i].push_back(i);
        tr[n + i - 1] = f[1];
    }
    for (int i = n - 1; i >= 1; --i)
        tr[i] = 1LL * tr[i * 2] * tr[i * 2 + 1] % P;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, t;
        cin >> u >> v >> t;
        e[i] = {t, u, v};
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> ask[i].first;
        ask[i].second = i;
    }
    sort(e + 1, e + m + 1);
    sort(ask + 1, ask + q + 1);
    int j = 1;
    for (int i = 1; i <= q; ++i)
    {
        while (j <= m && get<0>(e[j]) <= ask[i].first)
        {
            auto [t, u, v] = e[j++];
            link(id[u], id[v]);
        }
        ans[ask[i].second] = tr[1];
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
