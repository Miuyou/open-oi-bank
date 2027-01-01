#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
int f[N];
int phi(int n)
{
    int ans = n;
    for (int i = 2; i <= n / i; ++i)
    {
        if (n % i)
            continue;
        ans -= ans / i;
        while (n % i == 0)
            n /= i;
    }
    if (n > 1)
        ans -= ans / n;
    return ans;
}
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
int main()
{
    int r, c, a, m;
    cin >> r >> c >> a >> m;
    int t = phi(m);
    f[1] = 1;
    for (int i = 1; i <= r; ++i)
    {
        string s;
        cin >> s;
        for (int j = 1; j <= c; ++j)
        {
            if (s[j - 1] == '#')
            {
                f[j] = 0;
                continue;
            }
            long long v = 1LL * f[j] + f[j - 1];
            f[j] = v < t ? v : t + v % t;
        }
    }
    cout << power(a, f[c], m);
}
