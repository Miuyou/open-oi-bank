#include <bits/stdc++.h>
using namespace std;
const int N = 50;
struct rule
{
    int y, c;
};
vector<rule> v[N];
int a[N], b[N];
long long f[N], g[5010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    while (m--)
    {
        int x, y, c;
        cin >> x >> y >> c;
        v[x].push_back({y, c});
    }
    for (int x = n; x >= 1; --x)
    {
        fill(g, g + b[x] + 1, 0);
        for (auto e : v[x])
        {
            for (int j = b[x]; j >= e.c; --j)
                g[j] = max(g[j], g[j - e.c] + f[e.y]);
        }
        f[x] = a[x] + g[b[x]];
    }
    cout << f[1];
}
