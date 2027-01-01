#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, k, a[N], b[N], c[N];
pair<long long, int> solve(long long x)
{
    pair<long long, int> f = {0, 0}, g = {0, 0};
    for (int i = 1; i <= n; ++i)
    {
        auto t = make_pair(f.first - b[i] - x, f.second + 1);
        if (i > 1)
            t = max(t, g);
        g = make_pair(t.first + a[i], t.second);
        f = max(f, make_pair(g.first - c[i], g.second));
    }
    return f;
}
int main()
{
    cin >> n >> k;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i] >> c[i];
        s += abs(a[i]) + b[i] + c[i];
    }
    long long l = -2 * s, r = 2 * s;
    while (l < r)
    {
        long long m = l + (r - l + 1) / 2;
        if (solve(m).second >= k)
            l = m;
        else
            r = m - 1;
    }
    cout << solve(l).first + k * l;
}
