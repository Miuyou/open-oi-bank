#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int n, a[N], p[N], cnt[N];
int main()
{
    cin >> n;
    int m = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 2; i <= m; ++i)
        if (!p[i])
            for (int j = i; j <= m; j += i)
                if (!p[j])
                    p[j] = i;
    for (int i = 1; i <= n; ++i)
        for (int x = a[i]; x > 1; x /= p[x])
            ++cnt[p[x]];
    for (int i = 2; i <= m; ++i)
        if (cnt[i] % n)
        {
            puts("-1");
            return 0;
        }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = a[i];
        while (x > 1)
        {
            int t = p[x], k = 0;
            while (x % t == 0)
            {
                x /= t;
                ++k;
            }
            ans += max(0, k - cnt[t] / n);
        }
    }
    cout << ans;
}
