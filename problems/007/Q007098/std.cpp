#include <bits/stdc++.h>
using namespace std;
const int N = 3005, mod = 998244353;
int a[N], f[N];
long long g[N];
int main()
{
    int n, ans = 0;
    long long cnt = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        f[i] = g[i] = 1;
        for (int j = 1; j < i; ++j)
            if (a[j] < a[i])
            {
                if (f[j] + 1 > f[i])
                    f[i] = f[j] + 1, g[i] = g[j];
                else if (f[j] + 1 == f[i])
                    g[i] = (g[i] + g[j]) % mod;
            }
        if (f[i] > ans)
            ans = f[i], cnt = g[i];
        else if (f[i] == ans)
            cnt = (cnt + g[i]) % mod;
    }
    cout << ans << ' ' << cnt << '\n';
}
