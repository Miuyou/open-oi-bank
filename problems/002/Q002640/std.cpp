#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 1000000 + 10;
long long a[N];
int cnt[M], tag[M];
int main()
{
    int n, l, r;
    cin >> n >> l >> r;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    sort(a + 1, a + n + 1);
    n = unique(a + 1, a + n + 1) - a - 1;
    int best = n + 1, p = 0;
    long long ans = 0;
    for (int m = l; m <= r; ++m)
    {
        int mx = 0;
        long long s = 0;
        for (int i = 1; i <= n; ++i)
        {
            int x = a[i] % m;
            if (tag[x] != m)
            {
                tag[x] = m;
                cnt[x] = 0;
            }
            s += cnt[x];
            mx = max(mx, ++cnt[x]);
        }
        if (mx < best || (mx == best && s < ans))
        {
            best = mx;
            ans = s;
            p = m;
        }
    }
    cout << p << " " << best << " " << ans;
}
