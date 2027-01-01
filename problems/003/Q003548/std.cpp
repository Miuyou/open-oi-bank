#include <bits/stdc++.h>
using namespace std;
const int N = 60000 + 10;
vector<int> g[N], big;
vector<vector<int>> cnt;
int id[N];
bool mark[N];
long long a[N], base[N], tag[N];
int main()
{
    int n, m, q, S = 0;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= m; ++i)
    {
        int k;
        scanf("%d", &k);
        S += k;
        g[i].resize(k);
        for (int &x : g[i])
            scanf("%d", &x);
    }
    int B = sqrt(S);
    for (int i = 1; i <= m; ++i)
    {
        if ((int)g[i].size() <= B)
            continue;
        for (int x : g[i])
        {
            mark[x] = 1;
            base[i] += a[x];
        }
        cnt.emplace_back(m + 1);
        for (int j = 1; j <= m; ++j)
        {
            for (int x : g[j])
                cnt.back()[j] += mark[x];
        }
        for (int x : g[i])
            mark[x] = 0;
        big.push_back(i);
        id[i] = big.size();
    }
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            int v;
            scanf("%d", &v);
            if (id[x])
                tag[x] += v;
            else
            {
                for (int i : g[x])
                    a[i] += v;
                for (int i : big)
                    base[i] += 1LL * cnt[id[i] - 1][x] * v;
            }
        }
        else
        {
            long long ans = base[x];
            if (!id[x])
            {
                for (int i : g[x])
                    ans += a[i];
            }
            for (int i : big)
                ans += cnt[id[i] - 1][x] * tag[i];
            printf("%lld\n", ans);
        }
    }
}
