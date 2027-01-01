#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = N * 22;
int rt[N], ls[M], rs[M], L[M], R[M], mx[M], tot;
int build(int l, int r)
{
    int p = ++tot;
    L[p] = R[p] = mx[p] = r - l + 1;
    if (l < r)
    {
        int m = (l + r) / 2;
        ls[p] = build(l, m);
        rs[p] = build(m + 1, r);
    }
    return p;
}
int change(int u, int l, int r, int k)
{
    int p = ++tot;
    if (l == r)
    {
        L[p] = R[p] = mx[p] = !mx[u];
        return p;
    }
    int m = (l + r) / 2;
    int x = ls[p] = k <= m ? change(ls[u], l, m, k) : ls[u];
    int y = rs[p] = k > m ? change(rs[u], m + 1, r, k) : rs[u];
    L[p] = L[x] + (L[x] == m - l + 1 ? L[y] : 0);
    R[p] = R[y] + (R[y] == r - m ? R[x] : 0);
    mx[p] = max({mx[x], mx[y], R[x] + L[y]});
    return p;
}
int query(int p, int l, int r, int k)
{
    if (mx[p] < k)
        return 0;
    if (l == r)
        return l;
    int m = (l + r) / 2, x = ls[p], y = rs[p];
    if (mx[x] >= k)
        return query(x, l, m, k);
    if (R[x] + L[y] >= k)
        return m - R[x] + 1;
    return query(y, m + 1, r, k);
}
int main()
{
    int n, q;
    cin >> n >> q;
    rt[0] = build(1, n);
    for (int i = 1; i <= q; ++i)
    {
        int t, v, k;
        cin >> t >> v >> k;
        rt[i] = rt[v];
        if (t == 1)
            rt[i] = change(rt[v], 1, n, k);
        else
            cout << query(rt[v], 1, n, k) << '\n';
    }
}
