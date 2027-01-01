#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = N * 41;
int l[M], r[M], mn[M], root[N], pre[N], tot;
int update(int x, int a, int b, int p, int v)
{
    int y = ++tot;
    l[y] = l[x];
    r[y] = r[x];
    if (a == b)
    {
        mn[y] = v;
        return y;
    }
    int mid = (a + b) / 2;
    if (p <= mid)
        l[y] = update(l[x], a, mid, p, v);
    else
        r[y] = update(r[x], mid + 1, b, p, v);
    mn[y] = min(mn[l[y]], mn[r[y]]);
    return y;
}
int query(int x, int a, int b, int k)
{
    if (b < k || mn[x] >= k)
        return 0;
    if (a == b)
        return a;
    int mid = (a + b) / 2, y = query(l[x], a, mid, k);
    if (y)
        return y;
    return query(r[x], mid + 1, b, k);
}
int main()
{
    int n, q, z = 0;
    cin >> n >> q;
    mn[0] = n + 1;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        int t = root[i - 1];
        if (pre[x])
            t = update(t, 1, n, pre[x], n + 1);
        root[i] = update(t, 1, n, i, pre[x]);
        pre[x] = i;
    }
    while (q--)
    {
        int a, b;
        cin >> a >> b;
        a = (a + z) % n + 1;
        b = (b + z) % n + 1;
        if (a > b)
            swap(a, b);
        z = query(root[b], 1, n, a);
        if (z)
            z = z - a + 1;
        printf("%d\n", z);
    }
}
