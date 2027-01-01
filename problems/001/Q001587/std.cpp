#include <bits/stdc++.h>
using namespace std;
int x[500010], h[500010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &x[i], &h[i]);
    int l = 1, r = n;
    long long ans = 0, cnt = 0;
    while (l < r)
    {
        long long s = 1LL * (x[r] - x[l]) * min(h[r], h[l]);
        if (s > ans)
            ans = s, cnt = 0;
        if (s == ans)
            cnt++;
        if (h[l] <= h[r])
            ++l;
        else
            --r;
    }
    if (!ans)
        cnt = 1LL * n * (n - 1) / 2;
    cout << ans << " " << cnt;
}
