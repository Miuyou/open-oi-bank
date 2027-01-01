#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, k[N], a[N], c[N], ans[N];
vector<int> pos[N];
vector<pair<int, int>> ask[N];
void add(int x, int v)
{
    for (; x <= n; x += x & -x)
        c[x] += v;
}
int sum(int x)
{
    int res = 0;
    for (; x; x -= x & -x)
        res += c[x];
    return res;
}
int main()
{
    int m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
        scanf("%d", &k[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        ask[r].push_back({l, i});
    }
    for (int r = 1; r <= n; ++r)
    {
        int x = a[r], s = pos[x].size();
        if (s >= k[x])
            add(pos[x][s - k[x]], -1);
        pos[x].push_back(r);
        if (s + 1 >= k[x])
            add(pos[x][s + 1 - k[x]], 1);
        for (auto [l, i] : ask[r])
            ans[i] = sum(r) - sum(l - 1);
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
