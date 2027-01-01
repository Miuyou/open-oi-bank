#include <bits/stdc++.h>
using namespace std;
long long root(long long x)
{
    long long r = sqrtl(x);
    while ((r + 1) * (r + 1) <= x)
        ++r;
    while (r * r > x)
        --r;
    return r;
}
int main()
{
    long long n, ans = 0;
    cin >> n;
    for (long long l = 1, r; l * l <= n; l = r + 1)
    {
        long long q = n / (l * l);
        r = root(n / q);
        ans += (l + r) * (r - l + 1) / 2 * q;
    }
    cout << ans << '\n';
}
