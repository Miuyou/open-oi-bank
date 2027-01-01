#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N], odd;
bool vis[N];
int a[N], b[N], u[N], w[N], k, cnt;
void dfs(int x)
{
    vis[x] = 1;
    if (v[x].size() % 2)
        odd.push_back(x);
    for (auto y : v[x])
        if (!vis[y])
            dfs(y);
}
void add(int x, int y)
{
    u[++k] = x;
    w[k] = y;
}
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (vis[i])
            continue;
        odd.clear();
        dfs(i);
        cnt++;
        if (odd.empty())
            a[cnt] = b[cnt] = i;
        else
        {
            a[cnt] = odd[0];
            b[cnt] = odd[1];
            for (int j = 2; j < (int)odd.size(); j += 2)
                add(odd[j], odd[j + 1]);
        }
    }
    if (cnt > 1)
    {
        for (int i = 1; i <= cnt; ++i)
            add(b[i], a[i % cnt + 1]);
    }
    else if (a[1] != b[1])
        add(a[1], b[1]);
    printf("%d\n", k);
    for (int i = 1; i <= k; ++i)
        printf("%d %d\n", u[i], w[i]);
}
