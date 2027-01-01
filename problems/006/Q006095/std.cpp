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
int n, a[200010];
bool large(int i, int m)
{
    if (m <= 1)
        return 1;
    if (i == n || a[i] == 1)
        return a[i] >= m;
    int k = 0;
    for (long long v = 1; v < m; v *= a[i])
        ++k;
    return large(i + 1, k);
}
int get(int i, int m)
{
    if (m == 1)
        return 0;
    if (i == n)
        return a[i] % m;
    int p = phi(m), e = get(i + 1, p);
    if (large(i + 1, p))
        e += p;
    return power(a[i], e, m);
}
int main()
{
    int m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cout << get(1, m);
}
