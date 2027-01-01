#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int n, f[N];
char a[N], b[N];
int main()
{
    cin >> n >> a;
    for (int d = 1; d <= n; ++d)
        if (n % d == 0)
        {
            fill(b, b + d, '?');
            int t = 1;
            for (int i = 0; i < n; ++i)
                if (a[i] != '?')
                {
                    int j = i % d;
                    if (b[j] != '?' && b[j] != a[i])
                        t = 0;
                    b[j] = a[i];
                }
            for (int i = 0; i < d; ++i)
                if (b[i] == '?')
                    t = t * 2 % mod;
            for (int i = 1; i < d; ++i)
                if (d % i == 0)
                    t = (t - f[i] + mod) % mod;
            f[d] = t;
        }
    cout << f[n];
}
