#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    int origin = n;
    long long cnt = 1, sum = 1;
    for (int p = 2; p <= n / p; ++p)
    {
        if (n % p)
            continue;
        int e = 0;
        long long t = 1, s = 0;
        while (n % p == 0)
        {
            s += t;
            t *= p;
            n /= p;
            ++e;
        }
        cnt *= 2 * e + 1;
        sum *= s + (e + 1) * t;
    }
    if (n > 1)
    {
        cnt *= 3;
        sum *= 2LL * n + 1;
    }
    cout << (cnt - 1) / 2 << ' ' << sum - origin;
}
