#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long d[N], h[N];
int p[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        int w;
        scanf("%d%d", &p[i], &w);
        d[i] = d[p[i]] + w;
    }
    for (int i = 1; i <= n; ++i)
    {
        long long t;
        scanf("%lld", &t);
        if (t < 0)
            h[i] = 1LL << 60;
        else if (t < d[i])
        {
            cout << -1;
            return 0;
        }
        else
            h[i] = t - d[i];
    }
    for (int i = n; i > 1; --i)
        h[p[i]] = min(h[p[i]], h[i]);
    long long ans = h[1];
    for (int i = 2; i <= n; ++i)
        ans += h[i] - h[p[i]];
    cout << ans;
}
