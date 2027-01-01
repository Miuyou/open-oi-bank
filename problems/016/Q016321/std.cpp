#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct query
{
    int l, r, id, b;
    bool operator<(const query &x) const
    {
        if (b != x.b)
            return b < x.b;
        return b % 2 ? r > x.r : r < x.r;
    }
} q[N];
int a[N], c[N];
long long sum, res, ans[N];
void change(int x, int d)
{
    long long p = 1LL * c[x] * (c[x] - 1) / 2;
    int delta = d == 1 ? c[x] : 1 - c[x];
    res += delta * (sum - p);
    sum += delta;
    c[x] += d;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int len = sqrt(n);
    for (int i = 1; i <= m; ++i)
    {
        cin >> q[i].l >> q[i].r;
        q[i].id = i;
        q[i].b = (q[i].l - 1) / len;
    }
    sort(q + 1, q + m + 1);
    int l = 1, r = 0;
    for (int i = 1; i <= m; ++i)
    {
        while (l > q[i].l)
            change(a[--l], 1);
        while (r < q[i].r)
            change(a[++r], 1);
        while (l < q[i].l)
            change(a[l++], -1);
        while (r > q[i].r)
            change(a[r--], -1);
        ans[q[i].id] = res;
    }
    for (int i = 1; i <= m; ++i)
        cout << ans[i] << "\n";
}
