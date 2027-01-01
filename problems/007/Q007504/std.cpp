#include <bits/stdc++.h>
using namespace std;
const int N = 50005, M = 1000005;
int n, p[N], x[N], rt[N], ls[M], rs[M], id[M], tot;
long long c[N], f[N];
vector<int> bag[N], v[N];
long long val(int u, int z)
{
    return f[u] + 1LL * x[u] * x[u] - 2LL * x[u] * z;
}
void add(int &t, int l, int r, int u)
{
    if (!t)
    {
        t = ++tot;
        id[t] = u;
        return;
    }
    int mid = (l + r) / 2;
    if (val(u, mid) < val(id[t], mid))
        swap(u, id[t]);
    if (l == r)
        return;
    if (val(u, l) < val(id[t], l))
        add(ls[t], l, mid, u);
    else if (val(u, r) < val(id[t], r))
        add(rs[t], mid + 1, r, u);
}
long long query(int t, int l, int r, int z)
{
    if (!t)
        return 0;
    long long ans = min(0LL, val(id[t], z));
    if (l == r)
        return ans;
    int mid = (l + r) / 2;
    return min(ans, z <= mid ? query(ls[t], l, mid, z) : query(rs[t], mid + 1, r, z));
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        v[p[i]].push_back(i);
    }
    for (int u = n; u >= 1; --u)
    {
        int h = 0;
        for (int z : v[u])
            if (bag[z].size() > bag[h].size())
                h = z;
        if (h)
        {
            bag[u].swap(bag[h]);
            rt[u] = rt[h];
        }
        for (int z : v[u])
            if (z != h)
            {
                for (int k : bag[z])
                {
                    add(rt[u], 0, 1000000, k);
                    bag[u].push_back(k);
                }
                vector<int>().swap(bag[z]);
            }
        f[u] = c[u] + 1LL * x[u] * x[u] + query(rt[u], 0, 1000000, x[u]);
        add(rt[u], 0, 1000000, u);
        bag[u].push_back(u);
    }
    for (int i = 1; i <= n; ++i)
        cout << f[i] << (i == n ? '\n' : ' ');
}
