#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int n, k, a[N], p[N], cnt[N][18];
int main()
{
    cin >> n >> k;
    int m = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 2; i <= m; ++i)
        if (!p[i])
            for (int j = i; j <= m; j += i)
                p[j] = i;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int d = p[x], e = 0;
            while (x % d == 0)
            {
                x /= d;
                ++cnt[d][++e];
            }
        }
    }
    long long ans = 1;
    for (int i = 2; i <= m; ++i)
        for (int j = 1; j <= 17 && cnt[i][j] > n - k; ++j)
            ans = ans * i % mod;
    cout << ans;
}
