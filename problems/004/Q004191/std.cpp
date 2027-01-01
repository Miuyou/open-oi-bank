#include <bits/stdc++.h>
using namespace std;
long long f[5010];
void advance_row(int n, int m)
{
    for (int j = n; j >= 1; --j)
        f[j] = (f[j - 1] + j * f[j]) % m;
    f[0] = 0;
}
long long p[5010];
long long power(long long n, int m)
{
    long long a = 2, s = 1 % m;
    while (n)
    {
        if (n & 1)
            s = s * a % m;
        a = a * a % m;
        n >>= 1;
    }
    return s;
}
int main()
{
    long long n;
    int k, m;
    cin >> n >> k >> m;
    f[0] = 1 % m;
    for (int i = 1; i <= k; ++i)
        advance_row(i, m);
    int t = min<long long>(n, k);
    p[t] = power(n - t, m);
    for (int i = t - 1; i >= 0; --i)
        p[i] = p[i + 1] * 2 % m;
    long long w = 1, ans = 0;
    for (int i = 0; i <= t; ++i)
    {
        ans = (ans + f[i] * w % m * p[i]) % m;
        w = w * ((n - i) % m) % m;
    }
    cout << ans << "\n";
}
