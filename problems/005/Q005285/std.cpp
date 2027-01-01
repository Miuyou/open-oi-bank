#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = N * 21;
int l[M], r[M], mn[M], root[N], last[N], tot;
int add(int x, int a, int b, int p, int v)
{
    int y = ++tot;
    l[y] = l[x];
    r[y] = r[x];
    mn[y] = min(mn[x], v);
    if (a < b)
    {
        int mid = (a + b) / 2;
        if (p <= mid)
            l[y] = add(l[x], a, mid, p, v);
        else
            r[y] = add(r[x], mid + 1, b, p, v);
    }
    return y;
}
int get(int x, int a, int b, int p)
{
    if (!x || p <= a)
        return mn[x];
    int mid = (a + b) / 2;
    if (p > mid)
        return get(r[x], mid + 1, b, p);
    return min(get(l[x], a, mid, p), mn[r[x]]);
}
int main()
{
    int n, q, z = 0;
    cin >> n >> q;
    mn[0] = n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        root[i] = root[i - 1];
        if (last[x])
            root[i] = add(root[i], 1, n, last[x], i - last[x]);
        last[x] = i;
    }
    while (q--)
    {
        int a, b;
        cin >> a >> b;
        a = (a + z) % n + 1;
        b = (b + z) % n + 1;
        if (a > b)
            swap(a, b);
        z = get(root[b], 1, n, a);
        if (z == n)
            z = 0;
        printf("%d\n", z);
    }
}
