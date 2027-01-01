#include <bits/stdc++.h>
using namespace std;
const int s[] = {3, 5, 6, 9, 10, 12};
long long f[16], g[16];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a[4];
        for (int &v : a)
            cin >> v;
        for (int t : s)
        {
            long long best = -(1LL << 60);
            for (int x : s)
                if (__builtin_popcount(x & t) == 1)
                    best = max(best, f[x]);
            for (int j = 0; j < 4; ++j)
                if (t >> j & 1)
                    best += a[j];
            g[t] = best;
        }
        for (int x : s)
            f[x] = g[x];
    }
    long long ans = f[3];
    for (int x : s)
        ans = max(ans, f[x]);
    cout << ans;
}
