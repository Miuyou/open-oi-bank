#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m, a;
    cin >> n >> m >> a;
    long long ans = 0;
    for (long long l = 1, h; l <= n; l = h + 1)
    {
        long long v = n / l;
        h = n / v;
        long long x = l + (a - l % m + m) % m;
        if (x <= h)
            ans += ((h - x) / m + 1) * v;
    }
    cout << ans << '\n';
}
