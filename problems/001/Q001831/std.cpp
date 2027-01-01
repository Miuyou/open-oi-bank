#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int INF = 1000000000;
vector<int> v[N];
struct State
{
    int x, p;
};
State que[N * 2];
int a[N][2], b[N][2];
void bfs(int n, int s, int d[][2])
{
    for (int i = 1; i <= n; ++i)
        d[i][0] = d[i][1] = INF;
    int l = 0, r = 1;
    que[0] = {s, 0};
    d[s][0] = 0;
    while (l < r)
    {
        State u = que[l++];
        int p = u.p ^ 1;
        for (int y : v[u.x])
        {
            if (d[y][p] != INF)
                continue;
            d[y][p] = d[u.x][u.p] + 1;
            que[r++] = {y, p};
        }
    }
}
int main()
{
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    if (s == t)
    {
        cout << "0 1";
        return 0;
    }
    bfs(n, s, a);
    bfs(n, t, b);
    int ans = INF, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (b[i][0] == INF)
            continue;
        int best = INF;
        for (int p = 0; p <= 1; ++p)
        {
            if (a[i][p] == INF)
                continue;
            int k = max(a[i][p], b[i][0] / 2);
            if (k % 2 != p)
                ++k;
            best = min(best, k);
        }
        if (best == INF)
            continue;
        if (best < ans)
        {
            ans = best;
            cnt = 0;
        }
        if (best == ans)
            ++cnt;
    }
    cout << (ans == INF ? -1 : ans) << " " << cnt;
}
