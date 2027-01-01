#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long z = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            z = z * a % m;
        a = a * a % m;
    }
    return z;
}
int main()
{
    long long a, n, p;
    cin >> a >> n >> p;
    if (a % p == 0)
    {
        cout << 0;
        return 0;
    }
    if (n >= p - 1)
    {
        cout << 1;
        return 0;
    }
    long long k = 1;
    for (int i = 2; i <= n; ++i)
        k = k * i % (p - 1);
    cout << power(a, k, p);
}
