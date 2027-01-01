#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
struct Edge
{
    int v, a, b;
};
vector<Edge> g[N];
int n;
long long f[N];
bool check(int x)
{
    fill(f + 1, f + n + 1, -inf);
    f[1] = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (f[i] == -inf)
            continue;
        for (auto e : g[i])
            f[e.v] = max(f[e.v], f[i] + e.a - 1LL * e.b * x);
    }
    return f[n] >= 0;
}
int main()
{
    int m;
    cin >> n >> m;
    while (m--)
    {
        int u, v, a, b;
        scanf("%d%d%d%d", &u, &v, &a, &b);
        g[u].push_back({v, a, b});
    }
    int l = -1000000, r = 1000000;
    if (!check(l))
    {
        cout << "NO";
        return 0;
    }
    while (l < r)
    {
        int mid = l + (r - l + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
