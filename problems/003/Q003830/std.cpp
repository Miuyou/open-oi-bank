#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m;
    cin >> n >> m;
    long long ans = 0;
    for (long long l = 1, h; l <= m; l = h + 1)
    {
        long long v = n / l;
        h = v ? min(m, n / v) : m;
        long long even = h / 2 - (l - 1) / 2, len = h - l + 1;
        if (v % 2 == 0)
            ans += n % 2 * len;
        else
            ans += n % 2 ? even : len - even;
    }
    cout << ans << '\n';
}
