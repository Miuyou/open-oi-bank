#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 16;
const int mod = 1000000007;
int a[16], f[N];
long long w[N];
int main()
{
    int n, k;
    long long sum = 0;
    cin >> n >> k;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        sum += a[i];
    }
    if (sum % k)
    {
        cout << 0;
        return 0;
    }
    long long b = sum / k;
    f[0] = 1;
    for (int s = 1; s < (1 << n); ++s)
    {
        int x = s & -s;
        w[s] = w[s ^ x] + a[__builtin_ctz(x)];
        if (w[s] % b)
            continue;
        for (int t = s; t; t = (t - 1) & s)
        {
            if ((t & x) && w[t] == b)
                f[s] = (f[s] + f[s ^ t]) % mod;
        }
    }
    cout << f[(1 << n) - 1];
}
