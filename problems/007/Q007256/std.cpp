#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
struct Edge
{
    int y, c;
    long long w;
};
vector<Edge> v[N];
long long a[N], b[N], ans;
int ca[N], n, m;
int main()
{
    cin >> n >> m;
    for (int i = 0, u, x, c; i < m; ++i)
    {
        long long w;
        cin >> u >> x >> c >> w;
        v[u].push_back({x, c, w});
    }
    for (int u = 1; u <= n; ++u)
        for (auto e : v[u])
        {
            long long f = e.w + (ca[u] == e.c ? b[u] : a[u]);
            int x = e.y;
            if (ca[x] == e.c)
                a[x] = max(a[x], f);
            else if (f > a[x])
            {
                b[x] = a[x];
                a[x] = f;
                ca[x] = e.c;
            }
            else
                b[x] = max(b[x], f);
            ans = max(ans, f);
        }
    cout << ans << '\n';
}
