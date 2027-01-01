#include <bits/stdc++.h>
using namespace std;
long long cnt[200010];
int main()
{
    int n, dirs = 0;
    long long total = 0, ans = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        long long a;
        scanf("%d%lld", &d, &a);
        ans += a * (total - cnt[d] + 1);
        if (!cnt[d])
            ++dirs;
        cnt[d] += a;
        total += a;
        printf("%lld %lld\n", ans, dirs == 1 ? 0 : ans - 2 * total);
    }
}
