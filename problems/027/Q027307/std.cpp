#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Real = long double;
const int N = 1000 + 10;
const Real turn = 2 * acosl(-1);
ll x[N], y[N], r[N];
int n;

Real arc(int i, Real a, Real b)
{
    return r[i] * (r[i] * (b - a) + x[i] * (sinl(b) - sinl(a)) + y[i] * (cosl(a) - cosl(b))) / 2;
}

Real solve(int i)
{
    vector<pair<Real, Real>> seg;
    for (int j = 1; j <= n; ++j)
    {
        if (i == j)
            continue;
        ll u = x[j] - x[i], v = y[j] - y[i], d = u * u + v * v;
        ll s = r[j], t = r[i];
        if (d == 0 && s == t && j > i)
            continue;
        if (s >= t && d <= (s - t) * (s - t))
            return 0;
        if (d >= (s + t) * (s + t) || d <= (t - s) * (t - s))
            continue;
        ll b = d + t * t - s * s;
        Real h = atan2l(sqrtl(4 * d * t * t - b * b), b);
        Real l = atan2l(v, u) - h;
        if (l < 0)
            l += turn;
        Real end = l + 2 * h;
        seg.push_back({l, min(end, turn)});
        if (end > turn)
            seg.push_back({0, end - turn});
    }
    sort(seg.begin(), seg.end());
    Real cur = 0, area = 0;
    for (auto [l, u] : seg)
    {
        if (l > cur)
            area += arc(i, cur, l);
        cur = max(cur, u);
    }
    return area + arc(i, cur, turn);
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> y[i] >> r[i];
    Real ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += solve(i);
    cout << llroundl(ans) << "\n";
    return 0;
}
