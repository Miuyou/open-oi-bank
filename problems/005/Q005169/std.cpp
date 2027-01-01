#include <bits/stdc++.h>
using namespace std;
int n, q, a[200010];
struct node
{
    int x;
    bool operator<(const node &b) const
    {
        return a[x] > a[b.x];
    }
};
int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    while (q--)
    {
        int x, k;
        scanf("%d%d", &x, &k);
        priority_queue<node> h;
        h.push({x});
        long long ans = 0;
        while (k--)
        {
            int u = h.top().x;
            h.pop();
            ans += a[u];
            if (2 * u <= n)
                h.push({2 * u});
            if (2 * u + 1 <= n)
                h.push({2 * u + 1});
        }
        printf("%lld\n", ans);
    }
}
