#include <bits/stdc++.h>
using namespace std;
const int N = 30005, M = 11000005;
const long long inf = 4000000000000000000LL;
int n, p[N], x[N], ls[M], rs[M], id[M], tot;
long long c[N], f[N], slope[N], inter[N];
long long value(int u, int z)
{
    return slope[u] * z + inter[u];
}
int add(int old, int l, int r, int u)
{
    int t = ++tot;
    ls[t] = ls[old];
    rs[t] = rs[old];
    id[t] = id[old];
    int mid = (l + r) / 2;
    if (value(u, mid) < value(id[t], mid))
        swap(u, id[t]);
    if (l == r)
        return t;
    if (value(u, l) < value(id[t], l))
        ls[t] = add(ls[t], l, mid, u);
    else if (value(u, r) < value(id[t], r))
        rs[t] = add(rs[t], mid + 1, r, u);
    return t;
}
long long query(int t, int l, int r, int z)
{
    if (!t)
        return inf;
    long long ans = value(id[t], z);
    if (l == r)
        return ans;
    int mid = (l + r) / 2;
    if (z <= mid)
        return min(ans, query(ls[t], l, mid, z));
    return min(ans, query(rs[t], mid + 1, r, z));
}
int a[N], bit[N];
vector<int> v[N];
struct Event
{
    int u, type, mark;
};
vector<pair<int, int>> hist;
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = 2; i <= n; ++i)
    {
        cin >> p[i];
        v[p[i]].push_back(i);
    }
    vector<Event> st = {{1, 0, 0}};
    while (!st.empty())
    {
        Event e = st.back();
        st.pop_back();
        int u = e.u;
        if (e.type)
        {
            while ((int)hist.size() > e.mark)
            {
                auto z = hist.back();
                hist.pop_back();
                bit[z.first] = z.second;
            }
            continue;
        }
        long long best = 0;
        for (int k = a[u]; k; k -= k & -k)
            best = min(best, query(bit[k], 0, 1000000, x[u]));
        f[u] = c[u] + 1LL * x[u] * x[u] + best;
        slope[u] = -2LL * x[u];
        inter[u] = f[u] + 1LL * x[u] * x[u];
        int mark = hist.size();
        for (int k = a[u]; k <= n; k += k & -k)
        {
            hist.push_back({k, bit[k]});
            bit[k] = add(bit[k], 0, 1000000, u);
        }
        st.push_back({u, 1, mark});
        for (int z : v[u])
            st.push_back({z, 0, 0});
    }
    for (int i = 1; i <= n; ++i)
        cout << f[i] << (i == n ? '\n' : ' ');
}
