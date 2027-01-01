#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct Step
{
    int v, t[2], u;
} a[N];
int n, m, q, col[N];
bool heavy[N];
string s;
long long sum[N][2];
vector<pair<int, int>> e[N], big[N];
bool accept(long long d, int t, int u)
{
    if (d <= 0)
        return true;
    long long h = (d + t - 1) / t;
    return h <= 20 && u < (1LL << (20 - h));
}
void run(int id)
{
    for (int i = 1; i <= n; ++i)
    {
        col[i] = s[i - 1] - '0';
        sum[i][0] = sum[i][1] = 0;
    }
    long long cur = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (auto [j, w] : e[i])
        {
            if (i < j && col[i] == col[j])
                cur += w;
        }
        for (auto [j, w] : big[i])
            sum[j][col[i]] += w;
    }
    long long best = cur;
    for (int i = 1; i <= q; ++i)
    {
        int v = a[i].v, c = col[v];
        long long d = 0;
        if (heavy[v])
            d = sum[v][c ^ 1] - sum[v][c];
        else
        {
            for (auto [j, w] : e[v])
                d += col[j] == c ? -w : w;
        }
        if (!accept(d, a[i].t[id], a[i].u))
            continue;
        for (auto [j, w] : big[v])
        {
            sum[j][c] -= w;
            sum[j][c ^ 1] += w;
        }
        col[v] ^= 1;
        cur += d;
        best = min(best, cur);
    }
    cout << best << " " << cur << "\n";
}
int main()
{
    cin >> n >> m >> q >> s;
    for (int i = 1; i <= m; ++i)
    {
        int u, v, w;
        cin >> u >> v >> w;
        e[u].push_back({v, w});
        e[v].push_back({u, w});
    }
    int k = 1;
    while (k * k <= 2 * m)
        ++k;
    for (int i = 1; i <= n; ++i)
        if ((int)e[i].size() >= k)
        {
            heavy[i] = 1;
            for (auto [j, w] : e[i])
                big[j].push_back({i, w});
        }
    for (int i = 1; i <= q; ++i)
        cin >> a[i].v >> a[i].t[0] >> a[i].t[1] >> a[i].u;
    run(0);
    run(1);
}
