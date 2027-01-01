#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct Edge
{
    int y, id;
};
vector<Edge> v[N];
int d[N], a[N], b[N], child[M], total;
bool used[M], bad[M];
void dfs(int x)
{
    for (auto e : v[x])
    {
        int y = e.y, i = e.id;
        if (used[i])
            continue;
        used[i] = true;
        if (!d[y])
        {
            child[i] = y;
            d[y] = d[x] + 1;
            dfs(y);
            a[x] += a[y];
            b[x] += b[y];
        }
        else if (d[x] % 2 == d[y] % 2)
        {
            a[x]++;
            a[y]--;
            bad[i] = true;
            total++;
        }
        else
        {
            b[x]++;
            b[y]--;
        }
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back({y, i});
        v[y].push_back({x, i});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d[i])
            continue;
        d[i] = 1;
        dfs(i);
    }
    for (int i = 1; i <= m; ++i)
    {
        int x = child[i];
        bool ok = !total;
        if (total)
        {
            if (x)
                ok = a[x] == total && !b[x];
            else
                ok = total == 1 && bad[i];
        }
        putchar(ok ? '1' : '0');
    }
}
