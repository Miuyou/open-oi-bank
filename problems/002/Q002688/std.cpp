#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, a[N], w[N], last[N], cnt[N], num[N];
long long sum[N], ans[N];
vector<pair<int, int>> ask[N];
void add(int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
    {
        cnt[i] += d;
        sum[i] += 1LL * d * w[x];
    }
}
void get(int x, int i, int d)
{
    for (; x; x -= x & -x)
    {
        num[i] += cnt[x] * d;
        ans[i] += sum[x] * d;
    }
}
int main()
{
    int q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i], &w[i]);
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
            add(p, -1);
        p = r;
        add(r, 1);
        for (auto [l, i] : ask[r])
        {
            get(r, i, 1);
            get(l - 1, i, -1);
        }
    }
    for (int i = 1; i <= q; ++i)
        printf("%d %lld\n", num[i], ans[i]);
}
