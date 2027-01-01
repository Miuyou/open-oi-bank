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
const int N = 3005;
long long x[N], y[N], q[N], b[N], f[N];
int main()
{
    int n;
    cin >> n;
    q[0] = 1;
    for (int i = 0; i < n; ++i)
    {
        cin >> x[i] >> y[i];
        for (int j = i + 1; j >= 0; --j)
        {
            long long v = j ? q[j - 1] : 0;
            q[j] = (v - q[j] * x[i] % mod + mod) % mod;
        }
    }
    for (int i = 0; i < n; ++i)
    {
        b[n - 1] = q[n];
        for (int j = n - 2; j >= 0; --j)
            b[j] = (q[j + 1] + x[i] * b[j + 1]) % mod;
        long long v = 0;
        for (int j = n - 1; j >= 0; --j)
            v = (v * x[i] + b[j]) % mod;
        v = y[i] * power(v, mod - 2) % mod;
        for (int j = 0; j < n; ++j)
            f[j] = (f[j] + v * b[j]) % mod;
    }
    for (int j = 0; j < n; ++j)
        cout << f[j] << (j == n - 1 ? '\n' : ' ');
}
