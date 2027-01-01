#include <bits/stdc++.h>
using namespace std;
int p[200010], a[200010];
int main()
{
    int n, m;
    long long k, ans = 0;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> p[i] >> a[i];
    p[m + 1] = n + 1;
    if (k == 0)
    {
        for (int i = 1; i <= m + 1; ++i)
        {
            long long d = p[i] - p[i - 1] - 1;
            ans += d * (d + 1) / 2;
        }
    }
    else
    {
        int l = 1;
        long long s = 0;
        for (int r = 1; r <= m; ++r)
        {
            s += a[r];
            while (s > k)
                s -= a[l++];
            if (s == k)
                ans += 1LL * (p[l] - p[l - 1]) * (p[r + 1] - p[r]);
        }
    }
    cout << ans;
}
