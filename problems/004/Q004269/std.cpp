#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
long long a[1005], b[1005], f[10005];
int d, k;
long long c;
void read(long long v[])
{
    for (int i = 0; i <= d; ++i)
        cin >> v[i];
    for (int i = d - 1; i >= 0; --i)
        for (int j = i; j < d; ++j)
            v[j] = (v[j] + v[j + 1] * c) % mod;
}
int main()
{
    cin >> d >> k >> c;
    read(a);
    read(b);
    int h = 0;
    while (!b[h])
    {
        if (a[h])
        {
            cout << "NONE";
            return 0;
        }
        ++h;
    }
    long long t = power(b[h], mod - 2);
    for (int i = 0; i <= k; ++i)
    {
        long long v = h + i <= d ? a[h + i] : 0;
        for (int j = 1; j <= i && j + h <= d; ++j)
            v = (v - b[h + j] * f[i - j]) % mod;
        f[i] = (v + mod) * t % mod;
        cout << f[i] << (i == k ? '\n' : ' ');
    }
}
