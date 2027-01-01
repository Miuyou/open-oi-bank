#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n;
long long ans;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int dfs(int x, int fa)
{
    int s = 1;
    for (auto [y, w] : v[x])
        if (y != fa)
        {
            int t = dfs(y, x);
            ans += 1LL * t * (n - t) * w;
            s += t;
        }
    return s;
}
int main()
{
    cin >> n;
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        cin >> x >> y >> w;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    dfs(1, 0);
    cout << ans;
}
