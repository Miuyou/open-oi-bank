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
const int mod = 998244353;
int a[200010];
int main()
{
    int q, c = 0;
    cin >> q;
    long long z = 1;
    for (int i = 1; i <= q; ++i)
    {
        int t, x;
        cin >> t >> x;
        if (t == 1)
        {
            a[i] = x % mod;
            if (a[i])
                z = z * a[i] % mod;
            else
                ++c;
        }
        else
        {
            if (a[x])
                z = z * power(a[x], mod - 2, mod) % mod;
            else
                --c;
        }
        cout << (c ? 0 : z) << '\n';
    }
}
