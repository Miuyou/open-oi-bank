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
long long phi(long long x)
{
    long long z = x;
    for (long long i = 2; i * i <= x; ++i)
        if (x % i == 0)
        {
            z = z / i * (i - 1);
            while (x % i == 0)
                x /= i;
        }
    if (x > 1)
        z = z / x * (x - 1);
    return z;
}
int get(int a, int m)
{
    if (m == 1)
        return 0;
    int p = phi(m);
    return power(a, p + get(a, p), m);
}
int main()
{
    int a, m;
    cin >> a >> m;
    cout << get(a, m);
}
