#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = N * 22;
int rt[N], ls[M], rs[M], a[M], tot;
long long k[N], b[N];
long long get(int i, int x)
{
    return i ? k[i] * x + b[i] : 1LL << 62;
}
int add(int u, int l, int r, int i)
{
    int p = ++tot;
    ls[p] = ls[u];
    rs[p] = rs[u];
    a[p] = a[u];
    int m = (l + r) / 2;
    if (get(i, m) < get(a[p], m))
        swap(i, a[p]);
    if (!i || l == r)
        return p;
    if (get(i, l) < get(a[p], l))
        ls[p] = add(ls[p], l, m, i);
    else if (get(i, r) < get(a[p], r))
        rs[p] = add(rs[p], m + 1, r, i);
    return p;
}
long long query(int p, int l, int r, int x)
{
    if (!p)
        return 1LL << 62;
    long long z = get(a[p], x);
    if (l == r)
        return z;
    int m = (l + r) / 2;
    if (x <= m)
        return min(z, query(ls[p], l, m, x));
    return min(z, query(rs[p], m + 1, r, x));
}
int main()
{
    int n;
    cin >> n;
    rt[1] = add(0, 0, 1000000, 1);
    for (int i = 2; i <= n; ++i)
    {
        int p, c, x;
        cin >> p >> k[i] >> c >> x;
        b[i] = query(rt[p], 0, 1000000, x) + c;
        rt[i] = add(rt[p], 0, 1000000, i);
        cout << b[i] << (i == n ? '\n' : ' ');
    }
}
