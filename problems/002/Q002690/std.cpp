#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N], fst[N], last[N], num[N], cnt[N], s[N], u[N], v[N];
vector<pair<int, int>> ask[N];
void add(int x, int w)
{
    for (; x <= n; x += x & -x)
    {
        cnt[x]++;
        s[x] += w;
    }
}
void query(int x, int i, int d)
{
    for (; x; x -= x & -x)
    {
        u[i] += cnt[x] * d;
        v[i] += s[x] * d;
    }
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        int x = a[i];
        if (!fst[x])
            fst[x] = i;
        last[x] = i;
        num[x]++;
    }
    for (int i = 1; i <= q; ++i)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        ask[r].push_back({l, i});
    }
    for (int r = 1; r <= n; ++r)
    {
        int x = a[r];
        if (r == last[x])
            add(fst[x], num[x]);
        for (auto [l, i] : ask[r])
        {
            query(r, i, 1);
            query(l - 1, i, -1);
        }
    }
    for (int i = 1; i <= q; ++i)
        printf("%d %d\n", u[i], v[i]);
}
