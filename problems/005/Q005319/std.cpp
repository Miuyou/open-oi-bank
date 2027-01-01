#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, m, q, fa[N], sz[N], top, st[N], x[N], y[N], a[N], b[N];
long long d[N], w[N], mod;
vector<int> v[N * 4];
void add(int p, int l, int r, int ql, int qr, int i)
{
    if (ql <= l && r <= qr)
    {
        v[p].push_back(i);
        return;
    }
    int mid = (l + r) / 2;
    if (ql <= mid)
        add(p * 2, l, mid, ql, qr, i);
    if (qr > mid)
        add(p * 2 + 1, mid + 1, r, ql, qr, i);
}

int get(int p, long long &sum)
{
    sum = 0;
    while (p != fa[p])
    {
        sum += d[p];
        p = fa[p];
    }
    sum %= mod;
    return p;
}
bool join(int i)
{
    long long u, z;
    int p = get(a[i], u), r = get(b[i], z);
    long long t = (w[i] + u - z + mod) % mod;
    if (p == r)
        return !t;
    if (sz[p] < sz[r])
    {
        swap(p, r);
        t = (mod - t) % mod;
    }
    fa[r] = p;
    sz[p] += sz[r];
    d[r] = t;
    st[++top] = r;
    return 1;
}
void dfs(int p, int l, int r)
{
    int k = top;
    bool ok = 1;
    for (int i : v[p])
        if (!join(i))
        {
            ok = 0;
            break;
        }
    if (!ok)
    {
        for (int i = l; i <= r; ++i)
            puts("-2");
    }
    else if (l == r)
    {
        long long u, z;
        if (get(x[l], u) != get(y[l], z))
            puts("-1");
        else
            cout << (z - u + mod) % mod << '\n';
    }
    else
    {
        int mid = (l + r) / 2;
        dfs(p * 2, l, mid);
        dfs(p * 2 + 1, mid + 1, r);
    }
    while (top > k)
    {
        int t = st[top--];
        sz[fa[t]] -= sz[t];
        fa[t] = t;
        d[t] = 0;
    }
}

int main()
{
    cin >> n >> m >> q >> mod;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 1, l, r; i <= m; ++i)
    {
        cin >> a[i] >> b[i] >> w[i] >> l >> r;
        add(1, 1, q, l, r, i);
    }
    for (int i = 1; i <= q; ++i)
        cin >> x[i] >> y[i];
    dfs(1, 1, q);
}
