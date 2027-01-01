#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int y, w;
};
int n, s[N], rt, best;
long long l, r, ans;
bool vis[N];
vector<edge> v[N];
void findroot(int x, int fa, int sum)
{
    s[x] = 1;
    int t = 0;
    for (auto e : v[x])
        if (e.y != fa && !vis[e.y])
        {
            findroot(e.y, x, sum);
            s[x] += s[e.y];
            t = max(t, s[e.y]);
        }
    t = max(t, sum - s[x]);
    if (t < best)
    {
        best = t;
        rt = x;
    }
}
void dfs(int x, int fa, long long d, vector<long long> &a)
{
    a.push_back(d);
    s[x] = 1;
    for (auto [y, w] : v[x])
        if (y != fa && !vis[y])
        {
            dfs(y, x, d + w, a);
            s[x] += s[y];
        }
}
long long countpairs(vector<long long> &a, long long k)
{
    int i = 0, j = (int)a.size() - 1;
    long long t = 0;
    while (i < j)
    {
        if (a[i] + a[j] <= k)
        {
            t += j - i;
            ++i;
        }
        else
            --j;
    }
    return t;
}
long long calc(vector<long long> &a)
{
    sort(a.begin(), a.end());
    return countpairs(a, r) - countpairs(a, l - 1);
}
void work(int u, int sum)
{
    best = sum + 1;
    findroot(u, 0, sum);
    int x = rt;
    vis[x] = 1;
    vector<long long> all = {0};
    for (auto [y, w] : v[x])
        if (!vis[y])
        {
            vector<long long> a;
            dfs(y, x, w, a);
            ans -= calc(a);
            all.insert(all.end(), a.begin(), a.end());
        }
    ans += calc(all);
    for (auto e : v[x])
        if (!vis[e.y])
            work(e.y, s[e.y]);
}
int main()
{
    cin >> n >> l >> r;
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    work(1, n);
    cout << ans;
}
