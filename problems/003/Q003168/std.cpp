#include <bits/stdc++.h>
using namespace std;
long long a[1000010];
int main()
{
    int n, d;
    cin >> n >> d;
    long long tot = 0, bad = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        tot += a[i];
        if (!d && a[i])
            ++bad;
    }
    for (int i = 1; i <= min(n, d); ++i)
    {
        long long x = 0, y = 0;
        for (int j = i; j <= n; j += d)
        {
            long long t = max(y, x + a[j]);
            x = y;
            y = t;
        }
        bad += y;
    }
    cout << (bad == tot ? -1 : bad + 1) << "\n";
}
