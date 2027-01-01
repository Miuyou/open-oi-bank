#include <bits/stdc++.h>
using namespace std;
const long long neg = -4000000000000000000LL;
struct Mat
{
    long long a[2][2];
};
Mat mul(Mat x, Mat y)
{
    Mat z;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
        {
            z.a[i][j] = neg;
            for (int k = 0; k < 2; ++k)
                z.a[i][j] = max(z.a[i][j], x.a[i][k] + y.a[k][j]);
        }
    return z;
}
const int N = 100005;
int n, q, p[N], sz[N], son[N], top[N], dfn[N], rev[N], ed[N], tim;
long long a[N], f[N][2], g[N][2];
Mat tr[N * 4];
void split()
{
    for (int i = n; i >= 1; --i)
    {
        ++sz[i];
        sz[p[i]] += sz[i];
        if (sz[i] > sz[son[p[i]]])
            son[p[i]] = i;
    }
    for (int i = 1; i <= n; ++i)
        if (!p[i] || son[p[i]] != i)
        {
            for (int u = i; u; u = son[u])
            {
                top[u] = i;
                dfn[u] = ++tim;
                rev[tim] = u;
                ed[i] = tim;
            }
        }
}
Mat make(int u);
void build(int x, int l, int r)
{
    if (l == r)
    {
        tr[x] = make(rev[l]);
        return;
    }
    int mid = (l + r) / 2;
    build(x * 2, l, mid);
    build(x * 2 + 1, mid + 1, r);
    tr[x] = mul(tr[x * 2], tr[x * 2 + 1]);
}
void update(int x, int l, int r, int pos)
{
    if (l == r)
    {
        tr[x] = make(rev[l]);
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid)
        update(x * 2, l, mid, pos);
    else
        update(x * 2 + 1, mid + 1, r, pos);
    tr[x] = mul(tr[x * 2], tr[x * 2 + 1]);
}
Mat query(int x, int l, int r, int ql, int qr)
{
    if (ql <= l && r <= qr)
        return tr[x];
    int mid = (l + r) / 2;
    if (qr <= mid)
        return query(x * 2, l, mid, ql, qr);
    if (ql > mid)
        return query(x * 2 + 1, mid + 1, r, ql, qr);
    return mul(query(x * 2, l, mid, ql, qr), query(x * 2 + 1, mid + 1, r, ql, qr));
}
pair<long long, long long> chain(int u)
{
    Mat z = query(1, 1, n, dfn[u], ed[u]);
    return {max(z.a[0][0], z.a[0][1]), max(z.a[1][0], z.a[1][1])};
}
Mat make(int u)
{
    Mat z = {{{g[u][0], g[u][0]}, {g[u][1], neg}}};
    return z;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i][1] = a[i];
    }
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
    }
    split();
    for (int u = n; u >= 1; --u)
    {
        g[u][0] = f[u][0] - (son[u] ? max(f[son[u]][0], f[son[u]][1]) : 0);
        g[u][1] = f[u][1] - (son[u] ? f[son[u]][0] : 0);
        f[p[u]][0] += max(f[u][0], f[u][1]);
        f[p[u]][1] += f[u][0];
    }
    build(1, 1, n);
    while (q--)
    {
        int u;
        long long w;
        cin >> u >> w;
        g[u][1] += w - a[u];
        a[u] = w;
        while (u)
        {
            int t = top[u];
            auto old = chain(t);
            update(1, 1, n, dfn[u]);
            auto now = chain(t);
            u = p[t];
            g[u][0] += max(now.first, now.second) - max(old.first, old.second);
            g[u][1] += now.first - old.first;
        }
        auto z = chain(1);
        cout << max(z.first, z.second) << '\n';
    }
}
