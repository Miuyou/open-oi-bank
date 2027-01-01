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
struct Edge
{
    int u, v, w, c;
};
vector<Edge> e;
int solve(int n, int first)
{
    sort(e.begin(), e.end(), [first](Edge a, Edge b)
         {
        if(a.w!=b.w)return a.w<b.w;
        return (a.c==first)>(b.c==first); });
    d.init(n);
    int cnt = 0;
    for (auto [u, v, w, c] : e)
        if (d.merge(u, v))
            cnt += c;
    return cnt;
}
int main()
{
    int n, m;
    cin >> n >> m;
    e.resize(m);
    for (auto &[u, v, w, c] : e)
        cin >> u >> v >> w >> c;
    int l = solve(n, 0), r = solve(n, 1);
    cout << l << " " << r - l + 1;
}
