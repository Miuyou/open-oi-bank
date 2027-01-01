#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int n;
struct Op
{
    int t, l, r;
    ll x;
};
Op a[N];
struct Bit
{
    ll c[N];
    void add(int i, ll x)
    {
        for (; i <= n; i += i & -i)
            c[i] += x;
    }
    ll sum(int i)
    {
        ll s = 0;
        for (; i; i -= i & -i)
            s += c[i];
        return s;
    }
};
Bit k, b;
ll ans[N];
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> a[i].t >> a[i].l >> a[i].r >> a[i].x;
    set<int> s;
    for (int i = 1; i <= n; ++i)
        s.insert(i);
    for (int j = m; j >= 1; --j)
    {
        auto [t, l, r, x] = a[j];
        if (t == 2)
        {
            k.add(l, x);
            k.add(r + 1, -x);
            b.add(l, (1 - l) * x);
            b.add(r + 1, (l - 1) * x);
        }
        else
        {
            auto it = s.lower_bound(l);
            while (it != s.end() && *it <= r)
            {
                int i = *it;
                ans[i] = x + k.sum(i) * i + b.sum(i);
                it = s.erase(it);
            }
        }
    }
    for (int i : s)
        ans[i] = k.sum(i) * i + b.sum(i);
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << (i == n ? '\n' : ' ');
}
