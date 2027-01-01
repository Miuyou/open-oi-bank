#include <bits/stdc++.h>
using namespace std;
const int M = 200010;
int p[M], f[M], cnt;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!f[i])
            f[i] = p[++cnt] = i;
        for (int j = 1; j <= cnt && p[j] <= f[i] && p[j] <= n / i; ++j)
            f[p[j] * i] = p[j];
    }
}
int n;
long long ans = 1;
map<int, int> e[100010];
multiset<int> v[M];
int low(int d)
{
    return (int)v[d].size() == n ? *v[d].begin() : 0;
}
void work(int i, int x)
{
    while (x > 1)
    {
        int d = f[x], t = low(d);
        int &k = e[i][d];
        if (k)
            v[d].erase(v[d].find(k));
        while (x % d == 0)
        {
            x /= d;
            ++k;
        }
        v[d].insert(k);
        int now = low(d);
        while (t < now)
        {
            ans = ans * d % 998244353;
            ++t;
        }
    }
}
int a[100010], pos[100010], b[100010];
int main()
{
    int q, m = 1;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    for (int i = 1; i <= q; ++i)
    {
        cin >> pos[i] >> b[i];
        m = max(m, b[i]);
    }
    init(m);
    for (int i = 1; i <= n; ++i)
        work(i, a[i]);
    for (int i = 1; i <= q; ++i)
    {
        work(pos[i], b[i]);
        printf("%lld\n", ans);
    }
}
