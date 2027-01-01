#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, k, a[N], b[N];
pair<long long, int> solve(long long x)
{
    pair<long long, int> f = {0, 0}, g = {0, 0};
    for (int i = 1; i <= n; ++i)
    {
        auto t = max(f, g);
        g.first -= b[i - 1];
        g = max(f, g);
        g.first += a[i] - x;
        ++g.second;
        f = t;
    }
    return max(f, g);
}
int main()
{
    cin >> n >> k;
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s += abs(a[i]);
    }
    for (int i = 1; i < n; ++i)
    {
        cin >> b[i];
        s += b[i];
    }
    if (!k)
    {
        cout << 0;
        return 0;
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
