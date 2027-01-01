#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int l[N], r[N], sz[N], pri[N], v[N];
bool rev[N];
long long w[N], len[N], sum[N];
int tot;
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
    len[p] = len[l[p]] + w[p] + len[r[p]];
    sum[p] = sum[l[p]] + w[p] * v[p] + sum[r[p]];
}
void flip(int p)
{
    if (!p)
        return;
    swap(l[p], r[p]);
    rev[p] = !rev[p];
}
void push(int p)
{
    if (rev[p])
    {
        flip(l[p]);
        flip(r[p]);
        rev[p] = 0;
    }
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    push(p);
    if (k <= sz[l[p]])
    {
        y = p;
        split(l[p], k, x, l[p]);
    }
    else
    {
        x = p;
        split(r[p], k - sz[l[p]] - 1, r[p], y);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (pri[x] < pri[y])
    {
        push(x);
        r[x] = merge(r[x], y);
        up(x);
        return x;
    }
    push(y);
    l[y] = merge(x, l[y]);
    up(y);
    return y;
}
void cut(int p, long long k, int &x, int &y)
{
    if (!k)
    {
        x = 0;
        y = p;
        return;
    }
    int u = p, cnt = 0;
    while (u)
    {
        push(u);
        if (k <= len[l[u]])
            u = l[u];
        else
        {
            k -= len[l[u]];
            cnt += sz[l[u]] + 1;
            if (k <= w[u])
                break;
            k -= w[u];
            u = r[u];
        }
    }
    split(p, cnt, x, y);
    if (k == w[u])
        return;
    split(x, cnt - 1, x, u);
    int z = ++tot;
    v[z] = v[u];
    w[z] = w[u] - k;
    w[u] = k;
    up(u);
    up(z);
    x = merge(x, u);
    y = merge(z, y);
}
int main()
{
    int n, q, root = 0;
    cin >> n >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + n + 2 * q + 1, 1);
    shuffle(pri + 1, pri + n + 2 * q + 1, rng);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%d", &w[i], &v[i]);
        up(i);
        root = merge(root, i);
    }
    tot = n;
    while (q--)
    {
        int op, x, y, z;
        long long a, b;
        scanf("%d%lld%lld", &op, &a, &b);
        cut(root, a - 1, x, y);
        cut(y, b - a + 1, y, z);
        if (op == 1)
            flip(y);
        else
            printf("%lld\n", sum[y]);
        root = merge(merge(x, y), z);
    }
}
