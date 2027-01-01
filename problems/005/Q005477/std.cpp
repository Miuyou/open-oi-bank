#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
struct edge
{
    int y, w;
};
vector<edge> v[N];

long long k;
int a[N], cnt;
bool ok = 1, cut[N];
long long dfs(int x, int p)
{
    long long z = a[x];
    for (auto e : v[x])
        if (e.y != p)
        {
            long long t = dfs(e.y, x);
            if (!t)
            {
                cut[e.w] = 1;
                ++cnt;
            }
            z += t;
        }
    if (z > k)
        ok = 0;
    return z == k ? 0 : z;
}

int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y, w;
        cin >> x >> y;
        w = i;
        v[x].push_back({y, w});
        v[y].push_back({x, w});
    }
    if (dfs(1, 0) != 0 || !ok)
    {
        cout << -1;
        return 0;
    }
    cout << cnt;
    for (int i = 1; i < n; ++i)
        if (cut[i])
            cout << ' ' << i;
}
