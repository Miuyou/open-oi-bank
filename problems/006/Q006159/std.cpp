#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], cnt, m, mu[N], mn[N];
void init()
{
    mu[1] = 1;
    for (int i = 2; i <= m; ++i)
    {
        if (!mn[i])
        {
            mn[i] = p[++cnt] = i;
            mu[i] = -1;
        }
        for (int j = 1; j <= cnt && p[j] <= m / i; ++j)
        {
            int t = p[j] * i;
            mn[t] = p[j];
            if (i % p[j] == 0)
            {
                break;
            }
            mu[t] = -mu[i];
        }
    }
}
vector<int> v[N];
void build()
{
    for (int i = 1; i <= m; ++i)
        for (int j = i; j <= m; j += i)
            v[j].push_back(i);
}
vector<int> pos[N];
int n, q, a[N];
void read()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        m = max(m, a[i]);
    }
}
void prepare()
{
    init();
    build();
    for (int i = 1; i <= n; ++i)
        for (int d : v[a[i]])
            if (mu[d])
                pos[d].push_back(i);
}
int count(int l, int r, int x)
{
    int ans = 0;
    for (int d : v[x])
        if (mu[d])
        {
            auto &positions = pos[d];
            int c = upper_bound(positions.begin(), positions.end(), r) - lower_bound(positions.begin(), positions.end(), l);
            ans += mu[d] * c;
        }
    return ans;
}
int x[N], l[N], r[N], k[N];
int main()
{
    read();
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d%d%d%d", &l[i], &r[i], &x[i], &k[i]);
        m = max(m, x[i]);
    }
    prepare();
    for (int i = 1; i <= q; ++i)
    {
        int u = l[i], w = r[i] + 1;
        while (u < w)
        {
            int mid = (u + w) / 2;
            if (count(l[i], mid, x[i]) >= k[i])
                w = mid;
            else
                u = mid + 1;
        }
        printf("%d\n", u > r[i] ? -1 : u);
    }
}
