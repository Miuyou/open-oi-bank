#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Plan
{
    ll sum, last, b;
};
bool earlier(Plan x, Plan y)
{
    return x.sum < y.sum;
}
bool better(Plan x, Plan y)
{
    if (x.last != y.last)
        return x.last > y.last;
    if (x.sum != y.sum)
        return x.sum < y.sum;
    return x.b < y.b;
}
int main()
{
    int q;
    cin >> q;
    vector<ll> a(q);
    ll m = 0;
    for (ll &x : a)
    {
        cin >> x;
        m = max(m, x);
    }
    vector<Plan> p;
    for (ll b = 2; b * b * b <= m; ++b)
    {
        ll v = 1, s = 1;
        for (int k = 1; v <= (m - s) / b; ++k)
        {
            v *= b;
            s += v;
            if (k >= 3)
                p.push_back({s, v, b});
        }
    }
    sort(p.begin(), p.end(), earlier);
    vector<Plan> best(1, {0, 0, 0});
    vector<ll> cost;
    for (Plan x : p)
    {
        cost.push_back(x.sum);
        Plan y = best.back();
        best.push_back(better(x, y) ? x : y);
    }
    for (ll n : a)
    {
        int k = upper_bound(cost.begin(), cost.end(), n) - cost.begin();
        cout << best[k].last << " " << best[k].b << "\n";
    }
}
