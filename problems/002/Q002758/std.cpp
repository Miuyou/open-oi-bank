#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int P = 1000000007;
int id[N], color[N], a[N], w[N], pw[N], cnt, tiecnt;
vector<int> v[N];
long long cost[N][2], total;
bool ok = true;
void dfs(int x)
{
    id[x] = cnt;
    cost[cnt][a[x] ^ color[x] ^ 1] += w[x];
    for (int y : v[x])
    {
        if (!id[y])
        {
            color[y] = color[x] ^ 1;
            dfs(y);
        }
        else if (color[x] == color[y])
            ok = false;
    }
}
void adjust(int i, int sign)
{
    total += sign * min(cost[i][0], cost[i][1]);
    if (cost[i][0] == cost[i][1])
        tiecnt += sign;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d%d", &a[i], &w[i]);
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    pw[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        pw[i] = 2 * pw[i - 1] % P;
        if (id[i])
            continue;
        cnt++;
        dfs(i);
        adjust(cnt, 1);
    }
    while (q--)
    {
        int x, b, c;
        scanf("%d%d%d", &x, &b, &c);
        if (!ok)
        {
            puts("-1 0");
            continue;
        }
        int i = id[x];
        adjust(i, -1);
        cost[i][a[x] ^ color[x] ^ 1] -= w[x];
        a[x] = b;
        w[x] = c;
        cost[i][a[x] ^ color[x] ^ 1] += w[x];
        adjust(i, 1);
        printf("%lld %d\n", total, pw[tiecnt]);
    }
}
