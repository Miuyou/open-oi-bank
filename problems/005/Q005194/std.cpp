#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int l[N], r[N], a[N], c[N], sz[N], tot, root;
unsigned int w[N];
long long sum[N];
mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
void up(int x)
{
    sz[x] = sz[l[x]] + sz[r[x]] + c[x];
    sum[x] = sum[l[x]] + sum[r[x]] + 1LL * a[x] * c[x];
}
void split(int x, int v, int &p, int &q)
{
    if (!x)
    {
        p = q = 0;
        return;
    }
    if (a[x] <= v)
    {
        p = x;
        split(r[x], v, r[x], q);
    }
    else
    {
        q = x;
        split(l[x], v, p, l[x]);
    }
    up(x);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (w[x] < w[y])
    {
        r[x] = merge(r[x], y);
        up(x);
        return x;
    }
    l[y] = merge(x, l[y]);
    up(y);
    return y;
}
void insert(int v)
{
    int x, y, z;
    split(root, v, x, z);
    split(x, v - 1, x, y);
    if (!y)
    {
        y = ++tot;
        a[y] = v;
        w[y] = gen();
    }
    ++c[y];
    up(y);
    root = merge(merge(x, y), z);
}
long long get(int x, int k)
{
    if (k >= sz[x])
        return sum[x];
    if (k <= sz[l[x]])
        return get(l[x], k);
    k -= sz[l[x]];
    long long ans = sum[l[x]] + 1LL * a[x] * min(k, c[x]);
    if (k > c[x])
        ans += get(r[x], k - c[x]);
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        insert(x);
    }
    while (q--)
    {
        int t, x, y;
        cin >> t >> x;
        if (t == 1)
            insert(x);
        if (t == 2)
            split(root, x - 1, y, root);
        if (t == 3)
            printf("%lld\n", get(root, x));
    }
}
