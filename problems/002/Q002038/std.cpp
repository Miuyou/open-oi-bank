#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int goal[200010], f[200010];
int main()
{
    int n, k, m, t;
    cin >> n >> k >> m >> t;
    for (int j = 1; j <= k; ++j)
        goal[j] = (goal[j - 1] + t) % m;
    int s = 0;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        s = (s + x % m + m) % m;
        if (i == n)
            break;
        for (int j = min(i, k - 1); j; --j)
        {
            if (s != goal[j])
                continue;
            f[j] += f[j - 1];
            if (f[j] >= mod)
                f[j] -= mod;
        }
    }
    cout << (s == goal[k] ? f[k - 1] : 0);
}
