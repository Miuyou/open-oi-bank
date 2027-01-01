#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, w;
};
vector<edge> v[N];
int p[N];
long long a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = 1; i < n; ++i)
        v[i].push_back({i + 1, p[i] > p[i + 1]});
    for (int i = 1; i <= m; ++i)
    {
        int l, r, w;
        scanf("%d%d%d", &l, &r, &w);
        v[l].push_back({r, w});
    }
    long long ans = 0;
    for (int i = n; i >= 1; --i)
    {
        for (auto e : v[i])
            a[i] = max(a[i], a[e.y] + e.w);
        ans += a[i];
    }
    cout << ans;
}
