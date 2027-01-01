#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, k;
    cin >> n >> k;
    long long ans = n * k;
    for (long long l = 1, h; l <= n && l <= k; l = h + 1)
    {
        long long v = k / l;
        h = min(n, k / v);
        ans -= (l + h) * (h - l + 1) / 2 * v;
    }
    cout << ans << '\n';
}
