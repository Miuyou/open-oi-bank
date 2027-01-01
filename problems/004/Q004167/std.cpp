#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], cnt[N], need[N], rt[N], ls[N], rs[N], dep[N];
long long val[N], d[N];
int meld(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (val[x] > val[y])
        swap(x, y);
    rs[x] = meld(rs[x], y);
    if (dep[ls[x]] < dep[rs[x]])
        swap(ls[x], rs[x]);
    dep[x] = dep[rs[x]] + 1;
    return x;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int w, p;
        scanf("%d%d%d%d%d", &fa[i], &w, &cnt[i], &p, &need[i]);
        d[i] = d[fa[i]] + w;
        val[i] = p + d[i];
        if (cnt[i])
        {
            dep[i] = 1;
            rt[i] = i;
        }
    }
    long long ans = 0;
    for (int i = n; i >= 1; --i)
    {
        while (need[i])
        {
            int x = rt[i];
            if (!x)
            {
                cout << "NO";
                return 0;
            }
            int k = min(cnt[x], need[i]);
            ans += (val[x] - d[i]) * k;
            cnt[x] -= k;
            need[i] -= k;
            if (!cnt[x])
                rt[i] = meld(ls[x], rs[x]);
        }
        int p = fa[i];
        if (p)
            rt[p] = meld(rt[p], rt[i]);
    }
    cout << ans;
}
