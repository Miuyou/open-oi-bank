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
int n, q, a[N], c[N], block;
long long ans[N], sum;
struct query
{
    int l, r, id;
} b[N];
bool cmp(query x, query y)
{
    if (x.l / block != y.l / block)
        return x.l < y.l;
    return x.l / block % 2 ? x.r < y.r : x.r > y.r;
}
void change(int x, int k)
{
    for (int d : v[a[x]])
    {
        if (k < 0)
            --c[d];
        sum += k * mu[d] * c[d];
        if (k > 0)
            ++c[d];
    }
}
int main()
{
    cin >> n >> q;
    block = sqrt(n);
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        m = max(m, a[i]);
    }
    init();
    for (int i = 1; i <= m; ++i)
        if (mu[i])
            for (int j = i; j <= m; j += i)
                v[j].push_back(i);
    for (int i = 1; i <= q; ++i)
    {
        cin >> b[i].l >> b[i].r;
        b[i].id = i;
    }
    sort(b + 1, b + q + 1, cmp);
    int l = 1, r = 0;
    for (int i = 1; i <= q; ++i)
    {
        while (l > b[i].l)
            change(--l, 1);
        while (r < b[i].r)
            change(++r, 1);
        while (l < b[i].l)
            change(l++, -1);
        while (r > b[i].r)
            change(r--, -1);
        ans[b[i].id] = sum;
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
