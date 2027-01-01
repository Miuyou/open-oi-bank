#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
struct BIT
{
    vector<int> b;
    vector<long long> f;
    void build()
    {
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());
        f.resize(b.size() + 1);
    }
    void add(int y, int d)
    {
        int x = lower_bound(b.begin(), b.end(), y) - b.begin() + 1;
        for (int i = x; i < (int)f.size(); i += i & -i)
            f[i] += d;
    }
    long long query(int y)
    {
        int x = upper_bound(b.begin(), b.end(), y) - b.begin();
        long long s = 0;
        for (int i = x; i; i -= i & -i)
            s += f[i];
        return s;
    }
} tr[N];
int u[N], v[N], w[N], b[N], m;
bool openNow[N];
void change(int p, int sign)
{
    for (int i = u[p]; i <= m; i += i & -i)
        tr[i].add(v[p], sign * w[p]);
}
long long pre(int x, int y)
{
    int t = upper_bound(b + 1, b + m + 1, x) - b - 1;
    long long s = 0;
    for (int i = t; i; i -= i & -i)
        s += tr[i].query(y);
    return s;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d%d%d", &x, &y, &w[i]);
        u[i] = x + y;
        v[i] = x - y;
        b[i] = u[i];
    }
    sort(b + 1, b + n + 1);
    m = unique(b + 1, b + n + 1) - b - 1;
    for (int p = 1; p <= n; ++p)
    {
        u[p] = lower_bound(b + 1, b + m + 1, u[p]) - b;
        for (int i = u[p]; i <= m; i += i & -i)
            tr[i].b.push_back(v[p]);
    }
    for (int i = 1; i <= m; ++i)
        tr[i].build();
    for (int i = 1; i <= n; ++i)
    {
        openNow[i] = true;
        change(i, 1);
    }
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            int p;
            scanf("%d", &p);
            openNow[p] = !openNow[p];
            change(p, openNow[p] ? 1 : -1);
        }
        else
        {
            int x, y, d;
            scanf("%d%d%d", &x, &y, &d);
            int a = x + y, c = x - y;
            long long ans = pre(a + d, c + d) - pre(a - d - 1, c + d) - pre(a + d, c - d - 1) + pre(a - d - 1, c - d - 1);
            printf("%lld\n", ans);
        }
    }
}
