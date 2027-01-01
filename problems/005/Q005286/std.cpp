#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = N * 20;
int rt[N], ls[M], rs[M], cnt[M], tot;
long long s[M];
int add(int u, int l, int r, int x)
{
    int p = ++tot;
    cnt[p] = cnt[u] + 1;
    s[p] = s[u] + x;
    if (l < r)
    {
        int m = (l + r) / 2;
        ls[p] = x <= m ? add(ls[u], l, m, x) : ls[u];
        rs[p] = x > m ? add(rs[u], m + 1, r, x) : rs[u];
    }
    return p;
}
long long query(int u, int v, int l, int r, int k)
{
    if (l == r)
        return 1LL * l * k;
    int m = (l + r) / 2, d = cnt[ls[v]] - cnt[ls[u]];
    if (k <= d)
        return query(ls[u], ls[v], l, m, k);
    return s[ls[v]] - s[ls[u]] + query(rs[u], rs[v], m + 1, r, k - d);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        rt[i] = add(rt[i - 1], 1, n, x);
    }
    long long ans = 0;
    while (q--)
    {
        int x, y, z;
        cin >> x >> y >> z;
        int l = (x + ans) % n + 1, r = (y + ans) % n + 1;
        if (l > r)
            swap(l, r);
        int k = (z + ans) % (r - l + 1) + 1;
        ans = query(rt[l - 1], rt[r], 1, n, k);
        cout << ans << '\n';
    }
}
