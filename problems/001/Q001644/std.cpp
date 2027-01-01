#include <bits/stdc++.h>
using namespace std;
struct item
{
    long long c, w;
} a[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld%lld", &a[i].c, &a[i].w);
    sort(a + 1, a + n + 1, [](const item &x, const item &y)
         { return x.w < y.w; });
    long long ans = 1LL << 60;
    int l = 1, r = n;
    while (l < r)
    {
        ans = min(ans, a[l].w + a[r].w);
        long long t = min(a[l].c, a[r].c);
        a[l].c -= t;
        a[r].c -= t;
        if (!a[l].c)
            ++l;
        if (!a[r].c)
            --r;
    }
    if (l == r)
        ans = min(ans, 2 * a[l].w);
    cout << ans;
}
