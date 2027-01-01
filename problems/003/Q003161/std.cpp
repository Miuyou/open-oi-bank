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
int c[1000010];
int main()
{
    int n, m;
    cin >> n >> m;
    long long p = 1, d = 1, s = 0;
    for (int i = 1; i <= n; ++i)
        p = p * i % mod;
    for (int i = 1; i <= m; ++i)
    {
        int x;
        scanf("%d", &x);
        d = d * x % mod * (++c[x]) % mod;
        s += 1LL * x * (x - 1);
    }
    long long all = p * power(d, mod - 2) % mod;
    long long same = all * (s % mod) % mod * power(1LL * n * (n - 1), mod - 2) % mod;
    cout << same << " " << (all - same + mod) % mod << "\n";
}
