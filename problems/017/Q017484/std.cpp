#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long p[110], q[110];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int t = 1; t <= k; ++t)
        p[t] = q[t] = -inf;
    long long ans = -inf;
    for (int i = 1; i <= n; ++i)
    {
        long long h, a;
        cin >> h >> a;
        for (int t = min(i, k); t >= 1; --t)
        {
            long long f = a;
            if (t > 1)
                f += max(p[t - 1] + h, q[t - 1] - h);
            p[t] = max(p[t], f - h);
            q[t] = max(q[t], f + h);
            if (t == k)
                ans = max(ans, f);
        }
    }
    cout << ans;
}
