#include <bits/stdc++.h>
using namespace std;
struct Ask
{
    int l, r, id;
};
vector<Ask> g[101];
int a[500010], s[500010], ans[200010];
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= q; ++i)
    {
        int l, r, k;
        scanf("%d%d%d", &l, &r, &k);
        g[k].push_back({l, r, i});
    }
    for (int k = 1; k <= 100; ++k)
    {
        if (g[k].empty())
            continue;
        for (int i = 1; i <= n; ++i)
            s[i] = s[i - 1] + (k - a[i] % k) % k;
        for (auto [l, r, id] : g[k])
            ans[id] = s[r] - s[l - 1];
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
