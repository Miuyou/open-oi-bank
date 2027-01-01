#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], p[N];
vector<int> pos[1 << 16];
struct group
{
    int x, l;
};
group f[20], g[20];
int main()
{
    int n, m = 0;
    cin >> n;
    pos[0].push_back(0);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        p[i] = p[i - 1] ^ a[i];
        pos[p[i]].push_back(i);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int t = 1;
        g[1] = {a[i], i - 1};
        for (int j = 1; j <= m; ++j)
        {
            int x = f[j].x & a[i];
            if (g[t].x == x)
                g[t].l = f[j].l;
            else
                g[++t] = {x, f[j].l};
        }
        m = t;
        int r = i - 1;
        for (int j = 1; j <= m; ++j)
        {
            f[j] = g[j];
            auto &v = pos[f[j].x ^ p[i]];
            ans += upper_bound(v.begin(), v.end(), r) - lower_bound(v.begin(), v.end(), f[j].l);
            r = f[j].l - 1;
        }
    }
    cout << ans;
}
