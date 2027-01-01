#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], g[N];
int d[N], que[N];
bool vis[N];
int get(int s, vector<int> a[])
{
    int l = 0, r = 1;
    que[0] = s;
    vis[s] = 1;
    while (l < r)
    {
        int x = que[l++];
        for (auto y : a[x])
        {
            if (vis[y])
                continue;
            vis[y] = 1;
            que[r++] = y;
        }
    }
    for (int i = 0; i < r; ++i)
        vis[que[i]] = 0;
    return r - 1;
}
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        g[y].push_back(x);
        d[y]++;
    }
    int l = 0, r = 0;
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            que[r++] = i;
    while (l < r)
    {
        int x = que[l++];
        for (auto y : v[x])
            if (!--d[y])
                que[r++] = y;
    }
    if (r < n)
    {
        puts("-1");
        return 0;
    }
    int a = get(s, g) + 1, b = n - get(s, v);
    cout << a << " " << b << " " << b - a + 1;
}
