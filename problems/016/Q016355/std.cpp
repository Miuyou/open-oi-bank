#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct ask
{
    int l, r, d, id;
    bool operator<(const ask &b) const
    {
        return d < b.d;
    }
} a[N];
int n, q, h[N], cnt[N];
long long sum[N], ans[N], num[N];
pair<int, int> c[N];
void add(int x, int v)
{
    for (; x <= n; x += x & -x)
    {
        ++cnt[x];
        sum[x] += v;
    }
}
long long get(int x, int d)
{
    long long s = 0;
    for (; x; x -= x & -x)
        s += 1LL * d * cnt[x] - sum[x];
    return s;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i];
        if (i > 1)
            c[i] = {h[i] - h[i - 1], i};
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> a[i].l >> a[i].r >> a[i].d;
        a[i].id = i;
    }
    sort(c + 2, c + n + 1);
    sort(a + 1, a + q + 1);
    int j = 2;
    for (int i = 1; i <= q; ++i)
    {
        auto [l, r, d, id] = a[i];
        while (j <= n && c[j].first <= d)
        {
            add(c[j].second, c[j].first);
            ++j;
        }
        long long x = h[r] - h[l] - 1LL * (r - l) * d;
        long long s = x + 2 * (get(r, d) - get(l, d));
        ans[id] = (s + abs(x)) / 2;
        num[id] = abs(x) + 1;
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << " " << num[i] << "\n";
}
