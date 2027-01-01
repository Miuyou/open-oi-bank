#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int p[N], cnt[N], a[N], ans[1000010];
bool vis[N];
int main()
{
    int n, q, k = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &a[i]);
        k = max(k, a[i]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        int d = 0;
        for (int j = i; !vis[j]; j = p[j])
        {
            vis[j] = true;
            d++;
        }
        cnt[d] += d;
    }
    ans[0] = n;
    for (int i = 1; i <= n; ++i)
        if (cnt[i])
            for (int j = i; j <= k; j += i)
                ans[j] += cnt[i];
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[a[i]]);
}
