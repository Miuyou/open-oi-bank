#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int ls[N * 36], rs[N * 36], sum[N * 36], root[N], last[N], a[N], w[N], tot;
int modify(int old, int l, int r, int x, int d)
{
    int p = ++tot;
    sum[p] = sum[old] + d;
    ls[p] = ls[old];
    rs[p] = rs[old];
    if (l == r)
        return p;
    int mid = (l + r) / 2;
    if (x <= mid)
        ls[p] = modify(ls[old], l, mid, x, d);
    else
        rs[p] = modify(rs[old], mid + 1, r, x, d);
    return p;
}
int first(int p, int l, int r, int k)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2;
    if (sum[ls[p]] > k)
        return first(ls[p], l, mid, k);
    return first(rs[p], mid + 1, r, k - sum[ls[p]]);
}
int main()
{
    int n, mx = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = n; i >= 1; --i)
    {
        int x = a[i], u = root[i + 1];
        mx = max(mx, w[x]);
        if (last[x])
            u = modify(u, 1, n, last[x], -w[x]);
        root[i] = modify(u, 1, n, i, w[x]);
        last[x] = i;
    }
    for (int k = 1; k <= 2 * n; ++k)
    {
        int ans = 1;
        if (k < mx)
            ans = -1;
        else
        {
            int l = 1;
            while (sum[root[l]] > k)
            {
                l = first(root[l], 1, n, k);
                ++ans;
            }
        }
        printf("%d%c", ans, k == 2 * n ? '\n' : ' ');
    }
}
