#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N], t[N], last[N];
long long c[N], ans[N];
vector<pair<int, int>> ask[N];
void add(int x, int w)
{
    for (; x <= n; x += x & -x)
        c[x] += w;
}
long long sum(int x)
{
    long long s = 0;
    for (; x; x -= x & -x)
        s += c[x];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i], &t[i]);
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        ask[r].push_back({l, i});
    }
    for (int r = 1; r <= n; ++r)
    {
        int &p = last[a[r]];
        if (p)
            add(p, t[r] - t[p]);
        p = r;
        for (auto [l, i] : ask[r])
            ans[i] = sum(r) - sum(l - 1);
    }
    for (int i = 1; i <= q; ++i)
        printf("%lld\n", ans[i]);
}
