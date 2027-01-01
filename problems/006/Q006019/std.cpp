#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, a, b;
    cin >> n >> a >> b;
    long long ans = n + 1;
    for (long long p = 1, t = 0; p <= n; ++t)
    {
        if ((n - p) % b == 0)
        {
            long long x = (n - p) / b, c = t;
            for (int i = 0; i < t; ++i)
            {
                c += x % a;
                x /= a;
            }
            ans = min(ans, c + x);
        }
        if (a == 1 || p > n / a)
            break;
        p *= a;
    }
    cout << (ans > n ? -1 : ans);
}
