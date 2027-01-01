#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
vector<int> v[N];
int d[N][2];
struct node
{
    int x, p;
} que[N * 2];
int bfs(int s)
{
    memset(d, -1, sizeof d);
    int l = 0, r = 1;
    que[0] = {s, 0};
    d[s][0] = 0;
    while (l < r)
    {
        int x = que[l].x, p = que[l].p;
        l++;
        for (auto y : v[x])
        {
            if (d[y][p ^ 1] != -1)
                continue;
            d[y][p ^ 1] = d[x][p] + 1;
            que[r++] = {y, p ^ 1};
        }
    }
    return d[s][1];
}
int main()
{
    int n, m, ans = INT_MAX, cnt = 0;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        int t = bfs(i);
        if (t == -1)
            continue;
        if (t < ans)
        {
            ans = t;
            cnt = 1;
        }
        else if (t == ans)
            cnt++;
    }
    if (cnt)
        cout << ans << " " << cnt;
    else
        puts("-1 0");
}
