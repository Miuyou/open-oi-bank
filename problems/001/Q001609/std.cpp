#include <bits/stdc++.h>
using namespace std;
struct node
{
    int l, r;
} a[300010];
bool cmp(node x, node y)
{
    return x.r < y.r;
}
multiset<int> q;
int main()
{
    int n, k, ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i].l, &a[i].r);
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= k; ++i)
        q.insert(0);
    for (int i = 1; i <= n; ++i)
    {
        auto it = q.upper_bound(a[i].l);
        if (it == q.begin())
            continue;
        q.erase(--it);
        q.insert(a[i].r);
        ans++;
    }
    cout << ans;
}
