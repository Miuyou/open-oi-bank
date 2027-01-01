#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, p = 998244353;
int a[N], f[N], pw[N];
int main()
{
    int n, m = 0;
    cin >> n;
    pw[0] = 1;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        m = max(m, x);
        ++a[x];
        pw[i] = pw[i - 1] * 2 % p;
    }
    long long ans = 0;
    for (int i = m; i; --i)
    {
        int c = 0;
        long long t = 0;
        for (int j = i; j <= m; j += i)
        {
            c += a[j];
            t += f[j];
        }
        f[i] = (pw[c] - 1 - t % p + p) % p;
        ans = (ans + 1LL * f[i] * i % p * i) % p;
    }
    cout << ans;
}
