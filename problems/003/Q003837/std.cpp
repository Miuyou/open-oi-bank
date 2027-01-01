#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    long long ans = 0;
    for (long long l = 1, h; l <= n; l = h + 1)
    {
        long long v = n / l;
        h = n / v;
        ans += v * (v - 1) / 2 * (h - l + 1);
    }
    cout << ans << '\n';
}
