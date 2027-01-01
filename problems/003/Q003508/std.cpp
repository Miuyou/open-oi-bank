#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const long long inf = 1LL << 60;
long long f[N], g[N];
int a[N], q[N];
int main()
{
    int n, k, d;
    cin >> n >> k >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = -inf;
    }
    for (int t = 1; t <= k; ++t)
    {
        int l = 0, r = 0;
        g[0] = -inf;
        for (int i = 1; i <= n; ++i)
        {
            int j = i - 1;
            if (f[j] != -inf)
            {
                while (l < r && f[q[r - 1]] <= f[j])
                    --r;
                q[r++] = j;
            }
            while (l < r && q[l] < i - d)
                ++l;
            g[i] = l < r ? f[q[l]] + a[i] : -inf;
        }
        for (int i = 0; i <= n; ++i)
            f[i] = g[i];
    }
    long long ans = -inf;
    for (int i = n + 1 - d; i <= n; ++i)
        ans = max(ans, f[i]);
    if (ans == -inf)
        cout << "Impossible";
    else
        cout << ans;
}
