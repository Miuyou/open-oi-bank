#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct DSU
{
    int fa[N], sz[N], cnt;
    void init(int n)
    {
        cnt = n;
        for (int i = 1; i <= n; ++i)
        {
            fa[i] = i;
            sz[i] = 1;
        }
    }
    int find(int x)
    {
        if (fa[x] == x)
            return x;
        return fa[x] = find(fa[x]);
    }
    bool merge(int x, int y)
    {
        x = find(x);
        y = find(y);
        if (x == y)
            return false;
        if (sz[x] < sz[y])
            swap(x, y);
        fa[y] = x;
        sz[x] += sz[y];
        --cnt;
        return true;
    }
};
DSU d;
int main()
{
    int n, k;
    cin >> n >> k;
    vector<pair<int, int>> p(k);
    for (auto &[x, a] : p)
        cin >> a >> x;
    sort(p.begin(), p.end());
    vector<tuple<int, int, int>> e;
    for (int i = 1; i < k; ++i)
    {
        auto [x, a] = p[i - 1];
        auto [y, b] = p[i];
        if (a != b)
            e.push_back({y - x, a, b});
    }
    sort(e.begin(), e.end());
    d.init(n);
    long long ans = 0;
    for (auto [w, u, v] : e)
        if (d.merge(u, v))
            ans += w;
    cout << ans;
}
