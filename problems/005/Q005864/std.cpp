#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r, d = 1, ans = 0;
    cin >> l >> r;
    --l;
    for (int i = 2; d <= r; ++i)
    {
        long long x = d / gcd(d, (long long)i);
        long long e = x > r / i ? r + 1 : x * i;
        ans = (ans + (r / d - l / d - r / e + l / e) % 998244353 * i) % 998244353;
        d = e;
    }
    cout << ans;
}
