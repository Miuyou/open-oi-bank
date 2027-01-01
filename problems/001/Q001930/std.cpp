#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, cnt = 1, sum = 1;
    cin >> n;
    for (long long p = 2; p <= n / p; ++p)
    {
        if (n % p)
            continue;
        int e = 0;
        long long t = 1, s = 1;
        while (n % p == 0)
        {
            n /= p;
            ++e;
            t *= p;
            s += t;
        }
        cnt *= e + 1;
        sum *= s;
    }
    if (n > 1)
    {
        cnt *= 2;
        sum *= n + 1;
    }
    cout << cnt << ' ' << sum;
}
