#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct node
{
    int x, d;
};
vector<int> v[N];
queue<node> q;
int a[N], b[N];
int main()
{
    int n, m, c, g, r;
    cin >> n >> m >> c >> g >> r;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
    }
    fill(a + 1, a + n + 1, -1);
    fill(b + 1, b + n + 1, -1);
    a[1] = 0;
    q.push({1, 0});
    while (!q.empty())
    {
        node t = q.front();
        q.pop();
        int d = t.d + 1;
        for (int y : v[t.x])
        {
            if (a[y] == -1)
                a[y] = d;
            else if (a[y] != d && b[y] == -1)
                b[y] = d;
            else
                continue;
            q.push({y, d});
        }
    }
    if (b[n] == -1)
    {
        cout << -1;
        return 0;
    }
    long long ans = 0;
    for (int i = 1; i <= b[n]; ++i)
    {
        int t = ans % (g + r);
        if (t >= g)
            ans += g + r - t;
        ans += c;
    }
    cout << ans;
}
