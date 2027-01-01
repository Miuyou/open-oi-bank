#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
struct Record
{
    int c, p, x, t;
};
Record a[N];
ll sum[N], tim[N];
using Key = tuple<int, int, int>;
map<pair<int, int>, set<Key>> group;
set<tuple<ll, ll, int>> ranklist;
void update(int k, bool add)
{
    auto [c, p, x, t] = a[k];
    auto &g = group[{c, p}];
    ranklist.erase({-sum[c], tim[c], c});
    if (!g.empty())
    {
        sum[c] += get<0>(*g.begin());
        tim[c] -= get<1>(*g.begin());
    }
    if (add)
        g.insert({-x, t, k});
    else
        g.erase({-x, t, k});
    if (!g.empty())
    {
        sum[c] -= get<0>(*g.begin());
        tim[c] += get<1>(*g.begin());
    }
    ranklist.insert({-sum[c], tim[c], c});
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        ranklist.insert({0, 0, i});
    while (q--)
    {
        int k;
        cin >> k;
        if (a[k].c)
            update(k, false);
        cin >> a[k].c >> a[k].p >> a[k].x >> a[k].t;
        update(k, true);
        auto [s, t, c] = *ranklist.begin();
        cout << c << " " << -s << " " << t << "\n";
    }
}
