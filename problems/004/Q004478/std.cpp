#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
long long best = LLONG_MIN, ways;
struct Group
{
    int g;
    long long mx, num, all;
};
vector<Group> collect(int start, int d, int n)
{
    vector<Group> v;
    int g = 0;
    long long s = 0;
    for (int i = 0; i < n; ++i)
    {
        int x = start + i * d;
        g = gcd(g, a[x]);
        s += b[x];
        if (v.empty() || v.back().g != g)
            v.push_back({g, s, 1, 1});
        else
        {
            auto &t = v.back();
            ++t.all;
            if (s > t.mx)
                t.mx = s, t.num = 1;
            else if (s == t.mx)
                ++t.num;
        }
    }
    return v;
}
void update(long long x, long long k)
{
    if (x > best)
        best = x, ways = k;
    else if (x == best)
        ways += k;
}
void solve(int l, int r)
{
    if (l == r)
    {
        update(1LL * a[l] * b[l], 1);
        return;
    }
    int m = (l + r) / 2;
    solve(l, m);
    solve(m + 1, r);
    auto x = collect(m, -1, m - l + 1), y = collect(m + 1, 1, r - m);
    for (auto p : x)
        for (auto q : y)
        {
            int d = gcd(p.g, q.g);
            if (!d)
                update(0, p.all * q.all);
            else
                update(d * (p.mx + q.mx), p.num * q.num);
        }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    solve(1, n);
    cout << best << " " << ways;
}
