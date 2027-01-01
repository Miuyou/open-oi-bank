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
    int p, n;
    cin >> p >> n;
    long long z = 1;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        z = z * x % p;
    }
    cout << p - power(z, p - 2, p);
}
