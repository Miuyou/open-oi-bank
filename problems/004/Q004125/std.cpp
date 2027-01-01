#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int deg[N];
bool has[N], ans[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[y].push_back(x);
        ++deg[x];
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        if (!deg[i])
            q.push(i);
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        ans[x] = !has[x];
        for (int y : v[x])
        {
            has[y] |= ans[x];
            if (!--deg[y])
                q.push(y);
        }
    }
    for (int i = 1; i <= n; ++i)
        putchar(ans[i] ? '1' : '0');
}
