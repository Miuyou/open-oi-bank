#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    int k = 0;
    for (long long p = 2; p <= n / p; ++p)
    {
        if (n % p)
            continue;
        ++k;
        while (n % p == 0)
            n /= p;
    }
    if (n > 1)
        ++k;
    if (k < 3)
    {
        puts("0");
        return 0;
    }
    long long x = 1, y = 1;
    for (int i = 1; i <= k; ++i)
    {
        x *= 3;
        y *= 2;
    }
    cout << x - 3 * y + 3;
}
