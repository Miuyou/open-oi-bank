#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
int n, k, a[N];
pair<long long, int> solve(long long x)
{
    pair<long long, int> p = {0, 0}, q = p;
    for (int i = 1; i <= n; ++i)
    {
        auto t = max(q, make_pair(p.first + a[i] - x, p.second + 1));
        p = q;
        q = t;
    }
    return q;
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
    if (k > (n + 1) / 2)
    {
        cout << "Impossible";
        return 0;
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
