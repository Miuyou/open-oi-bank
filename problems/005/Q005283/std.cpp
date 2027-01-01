#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = N * 21;
int root[N], l[M], r[M], c[M], tot;
int add(int x, int a, int b, int p)
{
    int y = ++tot;
    c[y] = c[x] + 1;
    l[y] = l[x];
    r[y] = r[x];
    if (a < b)
    {
        int mid = (a + b) / 2;
        if (p <= mid)
            l[y] = add(l[x], a, mid, p);
        else
            r[y] = add(r[x], mid + 1, b, p);
    }
    return y;
}

int find(int u, int v, int a, int b, int t)
{
    if (c[v] - c[u] <= t)
        return 0;
    if (a == b)
        return a;
    int mid = (a + b) / 2, x = find(l[u], l[v], a, mid, t);
    if (x)
        return x;
    return find(r[u], r[v], mid + 1, b, t);
}
int main()
{
    int n, q, z = 0;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        root[i] = add(root[i - 1], 1, n, x);
    }
    while (q--)
    {
        int a, b, k;
        cin >> a >> b >> k;
        a = (a + z) % n + 1;
        b = (b + z) % n + 1;
        if (a > b)
            swap(a, b);
        z = find(root[a - 1], root[b], 1, n, (b - a + 1) / k);
        printf("%d\n", z);
    }
}
