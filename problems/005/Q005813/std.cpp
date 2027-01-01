#include <bits/stdc++.h>
using namespace std;
long long p[20];
int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    p[0] = 1;
    for (int i = 1; i <= 18; ++i)
        p[i] = p[i - 1] * 10;
    long long x = p[a - 1], ans = p[b];
    for (long long u = 1; u <= x; u *= 2)
    {
        if (x % u)
            break;
        for (long long d = u; d < p[c] && x % d == 0; d *= 5)
        {
            if (d < p[c - 1])
                continue;
            long long q = (p[b - 1] + d - 1) / d;
            while (gcd(q, x / d) > 1)
                ++q;
            ans = min(ans, q * d);
        }
    }
    cout << x << " " << ans;
}
