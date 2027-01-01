#include <bits/stdc++.h>
using namespace std;
long long p[45];
int e[45];
int main()
{
    long long n;
    cin >> n;
    int t = 0, k = 0;
    for (long long d = 2; d <= n / d; ++d)
    {
        if (n % d)
            continue;
        p[++t] = d;
        while (n % d == 0)
        {
            n /= d;
            ++e[t];
        }
        k = gcd(k, e[t]);
    }
    if (n > 1)
    {
        p[++t] = n;
        e[t] = 1;
        k = 1;
    }
    long long x = 1;
    for (int i = 1; i <= t; ++i)
        for (int j = 0; j < e[i] / k; ++j)
            x *= p[i];
    cout << k << ' ' << x;
}
