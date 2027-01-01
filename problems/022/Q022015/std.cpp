#include <bits/stdc++.h>
using namespace std;
long long a[200010];
bool accept(long long d, int t, int u)
{
    if (d <= 0)
        return true;
    long long h = (d + t - 1) / t;
    return h <= 20 && u < (1LL << (20 - h));
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long cur = 0;
    for (int i = 1; i < n; ++i)
        cur += abs(a[i] - a[i + 1]);
    long long best = cur;
    int cnt = 0;
    while (q--)
    {
        int i, j, t, u;
        cin >> i >> j >> t >> u;
        int p[] = {i - 1, i, j - 1, j};
        int m = unique(p, p + 4) - p;
        long long d = 0;
        for (int k = 0; k < m; ++k)
        {
            int x = p[k];
            if (x > 0 && x < n)
                d -= abs(a[x] - a[x + 1]);
        }
        swap(a[i], a[j]);
        for (int k = 0; k < m; ++k)
        {
            int x = p[k];
            if (x > 0 && x < n)
                d += abs(a[x] - a[x + 1]);
        }
        if (accept(d, t, u))
        {
            cur += d;
            best = min(best, cur);
            if (d > 0)
                ++cnt;
        }
        else
            swap(a[i], a[j]);
    }
    cout << best << " " << cur << " " << cnt;
}
