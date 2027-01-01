#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int ls[N], rs[N], fa[N], sz[N], cnt[N], n, rt;
long long a[N], tag[N];
vector<int> v[N];
long long s[N];
unsigned key[N];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
void up(int p)
{
    int x = ls[p], y = rs[p];
    cnt[p] = cnt[x] + cnt[y] + (p <= n);
    sz[p] = sz[x] + sz[y] + 1;
    s[p] = s[x] + s[y] + a[p];
    if (x)
        fa[x] = p;
    if (y)
        fa[y] = p;
}

void add(int p, long long d)
{
    if (!p)
        return;
    if (p <= n)
        a[p] += d;
    s[p] += d * cnt[p];
    tag[p] += d;
}
void push(int p)
{
    if (tag[p])
    {
        add(ls[p], tag[p]);
        add(rs[p], tag[p]);
        tag[p] = 0;
    }
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (key[x] < key[y])
    {
        push(x);
        rs[x] = merge(rs[x], y);
        up(x);
        return x;
    }
    push(y);
    ls[y] = merge(x, ls[y]);
    up(y);
    return y;
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    fa[p] = 0;
    push(p);
    if (sz[ls[p]] >= k)
    {
        y = p;
        split(ls[p], k, x, ls[p]);
    }
    else
    {
        x = p;
        split(rs[p], k - sz[ls[p]] - 1, rs[p], y);
    }
    up(p);
}
int pos(int x)
{
    int z = sz[ls[x]] + 1;
    while (fa[x])
    {
        int p = fa[x];
        if (rs[p] == x)
            z += sz[ls[p]] + 1;
        x = p;
    }
    return z;
}

void dfs(int x)
{
    rt = merge(rt, x);
    for (int y : v[x])
        dfs(y);
    rt = merge(rt, x + n);
}

int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 2, x; i <= n; ++i)
    {
        cin >> x;
        v[x].push_back(i);
    }
    for (int i = 1; i <= 2 * n; ++i)
    {
        up(i);
        key[i] = rnd();
    }
    dfs(1);
    while (q--)
    {
        int t, x, p, u, w;
        cin >> t >> x;
        int l = pos(x), r = pos(x + n);
        split(rt, r, p, w);
        split(p, l - 1, p, u);
        if (t == 1)
        {
            int y;
            cin >> y;
            rt = merge(p, w);
            split(rt, pos(y + n) - 1, p, w);
        }
        if (t == 2)
            cout << s[u] << '\n';
        if (t == 3)
        {
            int d;
            cin >> d;
            add(u, d);
        }
        rt = merge(merge(p, u), w);
    }
}
