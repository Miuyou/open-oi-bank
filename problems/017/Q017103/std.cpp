#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> l[N], r[N];
int u[N], v[N], w[N], m;
long long f[N], t[N];
void add(int x, long long y)
{
    for (; x <= m; x += x & -x)
        t[x] = max(t[x], y);
}
long long query(int x)
{
    long long ans = 0;
    for (; x; x -= x & -x)
        ans = max(ans, t[x]);
    return ans;
}
int main()
{
    int n, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        cin >> x >> y >> u[i] >> v[i] >> w[i];
        l[x].push_back(i);
        r[y].push_back(i);
    }
    for (int x = 1; x <= n; ++x)
    {
        for (int i : l[x])
            f[i] = query(u[i] - 1) + w[i];
        for (int i : r[x])
            add(v[i], f[i]);
    }
    cout << query(m);
}
