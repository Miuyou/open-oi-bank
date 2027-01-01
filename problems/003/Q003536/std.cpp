#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, k, c[N], a[N], b[N];
bool vis[N];
struct Node
{
    long long v;
    int id;
    bool operator<(const Node &t) const
    {
        return v > t.v;
    }
} d[N];
bool check(int x)
{
    for (int i = 1; i <= n; ++i)
        d[i] = {1000LL * a[i] - 1LL * x * b[i], c[i]};
    sort(d + 1, d + n + 1);
    fill(vis + 1, vis + m + 1, 0);
    int left = k - m;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int u = d[i].id;
        if (!vis[u])
            vis[u] = 1;
        else if (left)
            --left;
        else
            continue;
        ans += d[i].v;
    }
    return ans >= 0;
}
int main()
{
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d%d", &c[i], &a[i], &b[i]);
    int l = 0, r = 1000;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
