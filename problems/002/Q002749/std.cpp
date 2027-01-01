#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct edge
{
    int y, b;
};
vector<edge> v[N];
int id[N], c[N], cnt;
bool bad[N];
void dfs(int x)
{
    id[x] = cnt;
    for (auto e : v[x])
    {
        int y = e.y;
        if (!id[y])
        {
            c[y] = c[x] ^ e.b;
            dfs(y);
        }
        else if ((c[x] ^ c[y]) != e.b)
            bad[cnt] = 1;
    }
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (m--)
    {
        int x, y, b;
        scanf("%d%d%d", &x, &y, &b);
        v[x].push_back({y, b});
        v[y].push_back({x, b});
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[i])
            continue;
        cnt++;
        dfs(i);
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (bad[id[x]] || bad[id[y]])
            puts("CONFLICT");
        else if (id[x] != id[y])
            puts("UNKNOWN");
        else
            puts(c[x] == c[y] ? "SAME" : "DIFFERENT");
    }
}
