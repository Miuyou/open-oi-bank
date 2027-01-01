#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = N * 19;
int rt[N], last[N], ls[M], rs[M], mn[M], tot;
int add(int u, int l, int r, int x, int d)
{
    int p = ++tot;
    if (l == r)
    {
        mn[p] = d;
        return p;
    }
    int m = (l + r) / 2;
    ls[p] = x <= m ? add(ls[u], l, m, x, d) : ls[u];
    rs[p] = x > m ? add(rs[u], m + 1, r, x, d) : rs[u];
    mn[p] = min(mn[ls[p]], mn[rs[p]]);
    return p;
}
int get(int p, int l, int r, int x)
{
    if (l == r)
        return l;
    int m = (l + r) / 2;
    if (mn[ls[p]] < x)
        return get(ls[p], l, m, x);
    return get(rs[p], m + 1, r, x);
}

int main()
{
    int n, q, s = 0;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        rt[i] = add(rt[i - 1], 0, n, x, last[x]);
        last[x] = i;
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        l = (l + s) % n + 1;
        r = (r + s) % n + 1;
        if (l > r)
            swap(l, r);
        s = get(rt[r], 0, n, l);
        cout << s << '\n';
    }
}
