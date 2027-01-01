#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
int c[50][50], cnt;
long long work(long long x)
{
    int k = 0;
    long long ans = 1;
    for (long long p = 2; p * p <= x; ++p)
        if (x % p == 0)
        {
            int t = 0;
            while (x % p == 0)
            {
                x /= p;
                ++t;
            }
            k += t;
            ans = ans * c[k][t] % mod;
        }
    if (x > 1)
    {
        ++k;
        ans = ans * k % mod;
    }
    cnt += k;
    return ans;
}
int main()
{
    long long x, y;
    cin >> x >> y;
    c[0][0] = 1;
    for (int i = 1; i <= 40; ++i)
    {
        c[i][0] = 1;
        for (int j = 1; j <= i; ++j)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % mod;
    }
    long long g = gcd(x, y), a = work(x / g), b = work(y / g);
    cout << cnt << " " << a * b % mod;
}
