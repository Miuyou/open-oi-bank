#include <bits/stdc++.h>
using namespace std;
long long n;
__int128 get(long long x, long long y)
{
    return (__int128)x * x * x - (__int128)y * y * y;
}
int main()
{
    cin >> n;
    long long a = 0, b = 0;
    for (long long d = 1; d * d * d <= n; ++d)
        if (n % d == 0)
        {
            long long l = 1, r = 1000000000;
            while (l < r)
            {
                long long m = (l + r) / 2;
                if (get(m + d, m) >= n)
                    r = m;
                else
                    l = m + 1;
            }
            if (get(l + d, l) == n && (!a || l + d < a))
            {
                a = l + d;
                b = l;
            }
        }
    if (!a)
        cout << -1;
    else
        cout << a << " " << b;
}
