#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct bit
{
    vector<int> v;
    int c[N];
    long long s[N];
    void init()
    {
        sort(v.begin(), v.end());
        v.erase(unique(v.begin(), v.end()), v.end());
    }
    void add(int x)
    {
        int i = lower_bound(v.begin(), v.end(), x) - v.begin() + 1;
        for (; i <= (int)v.size(); i += i & -i)
        {
            ++c[i];
            s[i] += x;
        }
    }
    pair<int, long long> get(int x)
    {
        int i = upper_bound(v.begin(), v.end(), x) - v.begin(), k = 0;
        long long h = 0;
        for (; i; i -= i & -i)
        {
            k += c[i];
            h += s[i];
        }
        return {k, h};
    }
} L, R;
struct room
{
    int l, r;
} p[N];
struct query
{
    int a, b, d, id;
} e[N];
int cnt[N];
long long ans[N];
long long calc(int x, int d)
{
    auto [u, s] = L.get(x);
    auto [v, t] = R.get(x + d - 1);
    return 1LL * u * (x + 1) - s - 1LL * v * (x + d - 1) + t;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i].l >> p[i].r;
        L.v.push_back(p[i].l);
        R.v.push_back(p[i].r);
    }
    L.init();
    R.init();
    for (int i = 1; i <= q; ++i)
    {
        cin >> e[i].a >> e[i].b >> e[i].d;
        e[i].id = i;
    }
    sort(p + 1, p + n + 1, [](room x, room y)
         { return x.r - x.l > y.r - y.l; });
    sort(e + 1, e + q + 1, [](query x, query y)
         { return x.d > y.d; });
    int j = 1;
    for (int i = 1; i <= q; ++i)
    {
        auto [a, b, d, id] = e[i];
        while (j <= n && p[j].r - p[j].l + 1 >= d)
        {
            L.add(p[j].l);
            R.add(p[j].r);
            ++j;
        }
        cnt[id] = L.get(b).first - R.get(a + d - 2).first;
        ans[id] = calc(b, d) - calc(a - 1, d);
    }
    for (int i = 1; i <= q; ++i)
        cout << cnt[i] << " " << ans[i] << "\n";
}
