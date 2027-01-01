#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, p[N], st[N];
bool vis[N];
vector<int> v[N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            st[1] = i;
            int top = 1;
            vis[i] = 1;
            printf("%d ", i);
            while (top)
            {
                int x = st[top];
                if (p[x] == (int)v[x].size())
                {
                    --top;
                    continue;
                }
                int y = v[x][p[x]++];
                if (vis[y])
                    continue;
                st[++top] = y;
                vis[y] = 1;
                printf("%d ", y);
            }
        }
    puts("");
    memset(vis, 0, sizeof(vis));
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (!vis[i])
        {
            q.push(i);
            vis[i] = 1;
            while (!q.empty())
            {
                int x = q.front();
                q.pop();
                printf("%d ", x);
                for (int y : v[x])
                    if (!vis[y])
                    {
                        vis[y] = 1;
                        q.push(y);
                    }
            }
        }
}
