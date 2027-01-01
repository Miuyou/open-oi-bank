#include <bits/stdc++.h>
using namespace std;
const int N = 30010;
int a[N], cnt[N], num[N], sum[N], high, B, l = 1, r;
struct Change
{
    int p, x;
};
struct Query
{
    int l, r, t, id;
    bool operator<(const Query &b) const
    {
        if (l / B != b.l / B)
            return l / B < b.l / B;
        if (r / B != b.r / B)
            return r / B < b.r / B;
        return t < b.t;
    }
};
Change c[N];
Query ask[N];
array<int, 3> ans[N];
void add(int x, int d)
{
    int f = cnt[x];
    if (f)
    {
        --num[f];
        sum[f] -= x;
    }
    f = cnt[x] += d;
    if (f)
    {
        ++num[f];
        sum[f] += x;
    }
    if (f > high)
        high = f;
    if (high && !num[high])
        --high;
}
void applychange(int i)
{
    auto &t = c[i];
    bool inside = l <= t.p && t.p <= r;
    if (inside)
        add(a[t.p], -1);
    swap(a[t.p], t.x);
    if (inside)
        add(a[t.p], 1);
}
int main()
{
    int n, q, m = 0, k = 0;
    cin >> n >> q;
    B = max(1, (int)pow(max(n, q), 2.0 / 3));
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= q; ++i)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
            c[++m] = {x, y};
        else
        {
            ++k;
            ask[k] = {x, y, m, k};
        }
    }
    sort(ask + 1, ask + k + 1);
    int t = 0;
    for (int i = 1; i <= k; ++i)
    {
        auto [x, y, z, id] = ask[i];
        while (t < z)
            applychange(++t);
        while (t > z)
            applychange(t--);
        while (l > x)
            add(a[--l], 1);
        while (r < y)
            add(a[++r], 1);
        while (l < x)
            add(a[l++], -1);
        while (r > y)
            add(a[r--], -1);
        ans[id] = {high, num[high], sum[high]};
    }
    for (int i = 1; i <= k; ++i)
        cout << ans[i][0] << " " << ans[i][1] << " " << ans[i][2] << "\n";
}
