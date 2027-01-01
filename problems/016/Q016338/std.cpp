#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], cnt[N], f[N];
long long g[N];
set<int> miss;
void add(int x, int d)
{
    for (int i = x + 1; i <= n + 2; i += i & -i)
    {
        f[i] += d;
        g[i] += d * x;
    }
}
void change(int x, int d)
{
    if (!cnt[x])
        miss.erase(x);
    if (cnt[x] == 1)
        add(x, -1);
    cnt[x] += d;
    if (!cnt[x])
        miss.insert(x);
    if (cnt[x] == 1)
        add(x, 1);
}
pair<int, long long> get(int x)
{
    int c = 0;
    long long s = 0;
    for (int i = x; i; i -= i & -i)
    {
        c += f[i];
        s += g[i];
    }
    return {c, s};
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 0; i <= n + 1; ++i)
        miss.insert(i);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        change(a[i], 1);
    }
    while (q--)
    {
        int i, x;
        cin >> i >> x;
        change(a[i], -1);
        a[i] = x;
        change(a[i], 1);
        int p = *miss.begin(), r = *next(miss.begin());
        auto [u, s] = get(p);
        auto [v, t] = get(r);
        long long ans = 1LL * n * r - 1LL * u * (r - p) - 1LL * (v - u) * r + (t - s);
        cout << ans << "\n";
    }
}
