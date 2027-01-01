#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct event
{
    int x, op, l, r, w;
    bool operator<(const event &a) const
    {
        if (x != a.x)
            return x < a.x;
        return op < a.op;
    }
};
long long c[N], ans[N];
int m;
void add(int x, int w)
{
    for (; x <= m; x += x & -x)
        c[x] += w;
}
long long query(int x)
{
    long long res = 0;
    for (; x; x -= x & -x)
        res += c[x];
    return res;
}
int main()
{
    int n, q;
    cin >> n >> q;
    vector<event> a;
    vector<int> y;
    while (n--)
    {
        int l, r, b, t, w;
        scanf("%d%d%d%d%d", &l, &r, &b, &t, &w);
        a.push_back({l, 0, b, t, w});
        a.push_back({r, 2, b, t, -w});
    }
    for (int i = 1; i <= q; ++i)
    {
        int x, b;
        scanf("%d%d", &x, &b);
        a.push_back({x, 1, b, b, i});
        y.push_back(b);
    }
    sort(a.begin(), a.end());
    sort(y.begin(), y.end());
    y.erase(unique(y.begin(), y.end()), y.end());
    m = y.size();
    for (auto [x, op, l, r, w] : a)
    {
        int u = lower_bound(y.begin(), y.end(), l) - y.begin() + 1;
        if (op == 1)
            ans[w] = query(u);
        else
        {
            int v = upper_bound(y.begin(), y.end(), r) - y.begin() + 1;
            add(u, w);
            add(v, -w);
        }
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", ans[i]);
}
