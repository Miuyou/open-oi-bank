#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct node
{
    int x, l, r, d;
    bool operator<(const node &a) const
    {
        return x == a.x ? d > a.d : x < a.x;
    }
} v[N];
int y[N], cnt[N * 4], len[N * 4], num[N * 4];
bool L[N * 4], R[N * 4];
void add(int p, int l, int r, int x, int z, int d)
{
    int u = p * 2, w = u + 1;
    if (x <= l && r <= z)
        cnt[p] += d;
    else
    {
        int m = (l + r) / 2;
        if (x <= m)
            add(u, l, m, x, z, d);
        if (z > m)
            add(w, m + 1, r, x, z, d);
    }
    if (cnt[p])
    {
        len[p] = y[r + 1] - y[l];
        num[p] = 1;
        L[p] = R[p] = 1;
    }
    else if (l == r)
    {
        len[p] = num[p] = 0;
        L[p] = R[p] = 0;
    }
    else
    {
        len[p] = len[u] + len[w];
        num[p] = num[u] + num[w] - (R[u] && L[w]);
        L[p] = L[u];
        R[p] = R[w];
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r, b, t;
        cin >> l >> r >> b >> t;
        v[i] = {l, b, t, 1};
        v[i + n] = {r, b, t, -1};
        y[i] = b;
        y[i + n] = t;
    }
    n *= 2;
    sort(v + 1, v + n + 1);
    sort(y + 1, y + n + 1);
    int m = unique(y + 1, y + n + 1) - y - 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans += 2LL * num[1] * (v[i].x - v[i - 1].x);
        int l = lower_bound(y + 1, y + m + 1, v[i].l) - y;
        int r = lower_bound(y + 1, y + m + 1, v[i].r) - y;
        int old = len[1];
        add(1, 1, m - 1, l, r - 1, v[i].d);
        ans += abs(len[1] - old);
    }
    cout << ans;
}
