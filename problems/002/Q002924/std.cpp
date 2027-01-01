#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, n;
    cin >> a >> b >> n;
    long long g = gcd(a, b), u = b / g, v = a / g;
    long long best = LLONG_MAX, cnt = 0;
    for (long long y = 0; y < v; ++y)
    {
        long long x = max(0LL, n - b * y + a - 1) / a;
        long long s = a * x + b * y;
        if (s < best)
        {
            best = s;
            cnt = x + y - x / u * (u - v);
        }
    }
    cout << best << ' ' << cnt << '\n';
}
