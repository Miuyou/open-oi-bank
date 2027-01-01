#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long m, ans = 1;
    cin >> m;
    for (long long p = 2; p <= m / p; ++p)
    {
        if (m % p)
            continue;
        long long t = 1;
        while (m % p == 0)
        {
            m /= p;
            t *= p;
        }
        ans *= t - t / p + 1;
    }
    cout << ans * m;
}
