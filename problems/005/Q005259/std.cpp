#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int ls[N], rs[N], sz[N], a[N];
unsigned key[N];
mt19937 rnd(chrono::steady_clock::now().time_since_epoch().count());
int fa[N];
long long s[N];
void up(int p)
{
    int x = ls[p], y = rs[p];
    sz[p] = sz[x] + sz[y] + 1;
    if (x)
        fa[x] = p;
    if (y)
        fa[y] = p;
    s[p] = s[x] + a[p] + s[y];
}

void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    fa[p] = 0;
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
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (key[x] < key[y])
    {
        rs[x] = merge(rs[x], y);
        up(x);
        return x;
    }
    ls[y] = merge(x, ls[y]);
    up(y);
    return y;
}

int main()
{
    int n, q, rt = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        key[i] = rnd();
        up(i);
        rt = merge(rt, i);
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int k = sz[ls[x]] + 1;
        for (int j = x; fa[j]; j = fa[j])
            if (rs[fa[j]] == j)
                k += sz[ls[fa[j]]] + 1;
        int u, v, w, t;
        split(rt, k, u, v);
        split(u, k - 1, u, t);
        long long ans = 0;
        if (k <= y)
        {
            split(v, y - k, w, v);
            ans = s[w];
            rt = merge(merge(u, w), merge(t, v));
        }
        else
        {
            split(u, y - 1, u, w);
            ans = s[w];
            rt = merge(merge(u, t), merge(w, v));
        }
        cout << k << ' ' << ans << '\n';
    }
}
