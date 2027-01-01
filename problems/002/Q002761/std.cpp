#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10, mod = 1000000007;
struct edge
{
    int y, b;
};
vector<edge> v[N];
int c[N];
bool dfs(int x)
{
    for (auto e : v[x])
    {
        int y = e.y;
        if (c[y] < 0)
        {
            c[y] = c[x] ^ e.b;
            if (!dfs(y))
                return 0;
        }
        else if ((c[x] ^ c[y]) != e.b)
            return 0;
    }
    return 1;
}
int main()
{
    int n, m, k, ans = 1;
    cin >> n >> m >> k;
    while (k--)
    {
        int x, y, b;
        scanf("%d%d%d", &x, &y, &b);
        y += n;
        v[x].push_back({y, b});
        v[y].push_back({x, b});
    }
    fill(c + 1, c + n + m + 1, -1);
    c[n + 1] = 0;
    if (!dfs(n + 1))
    {
        puts("0");
        return 0;
    }
    for (int i = 1; i <= n + m; ++i)
    {
        if (c[i] != -1)
            continue;
        c[i] = 0;
        if (!dfs(i))
        {
            puts("0");
            return 0;
        }
        ans = ans * 2 % mod;
    }
    cout << ans;
}
