#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct Edge
{
    int y, w, id;
};
vector<Edge> v[N];
int low[N], pre[N];
int main()
{
    int n, m, r;
    cin >> n >> m >> r;
    fill(low + 1, low + n + 1, INT_MAX);
    for (int i = 1; i <= m; ++i)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        v[x].push_back({y, w, i});
        low[y] = min(low[y], w);
    }
    queue<int> q;
    q.push(r);
    long long ans = 0;
    int cnt = 1;
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (auto [y, w, id] : v[x])
        {
            if (y == r || pre[y] || w != low[y])
                continue;
            pre[y] = id;
            ans += w;
            ++cnt;
            q.push(y);
        }
    }
    if (cnt != n)
    {
        cout << "NO";
        return 0;
    }
    cout << ans << "\n";
    for (int i = 1; i <= n; ++i)
        printf("%d ", pre[i]);
}
