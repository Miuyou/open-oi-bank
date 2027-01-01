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
long long a[5005], b[5005], q[5005];
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 0; i <= n; ++i)
        cin >> a[i];
    for (int i = 0; i <= d; ++i)
        cin >> b[i];
    long long inv = power(b[d], mod - 2);
    for (int i = n; i >= d; --i)
    {
        q[i - d] = a[i] * inv % mod;
        for (int j = 0; j <= d; ++j)
            a[i - d + j] = (a[i - d + j] - q[i - d] * b[j] % mod + mod) % mod;
    }
    int h = max(0, n - d);
    for (int i = 0; i <= h; ++i)
        cout << q[i] << (i == h ? '\n' : ' ');
    for (int i = 0; i < d; ++i)
        cout << a[i] << (i + 1 == d ? '\n' : ' ');
}
