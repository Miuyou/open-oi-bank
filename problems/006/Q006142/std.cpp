#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
long long a[N], w[N], h[N], s[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        h[i] = w[i];
    }
    for (int i = 1; i <= n; ++i)
        for (int j = i + i; j <= n; j += i)
            h[j] = (h[j] - h[i]) % mod;
    for (int i = 1; i <= n; ++i)
    {
        long long t = 0;
        for (int j = i; j <= n; j += i)
            t += a[j];
        t = t % mod * h[i] % mod;
        for (int j = i; j <= n; j += i)
            s[j] += t;
    }
    for (int i = 1; i <= n; ++i)
    {
        long long x = (s[i] - a[i] * w[i]) % mod;
        cout << (x + mod) * a[i] % mod << " ";
    }
}
