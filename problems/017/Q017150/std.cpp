#include <bits/stdc++.h>
using namespace std;
int a[200010];
long long f[10010];
int main()
{
    int n, m;
    cin >> n >> m;
    while (n--)
    {
        int t, k, h, w;
        cin >> t >> k >> h >> w;
        for (int j = 1; j <= t; ++j)
        {
            int x;
            cin >> x;
            a[j] = max(0, h - x);
        }
        sort(a + 1, a + t + 1);
        long long c = 0;
        for (int j = 1; j <= k; ++j)
            c += a[j];
        for (int j = m; j >= c; --j)
            f[j] = max(f[j], f[j - c] + w);
    }
    cout << f[m];
}
