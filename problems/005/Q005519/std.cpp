#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, d[N], mark[N], nxt[N];
vector<int> v[N];
queue<int> q;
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
    for (int i = 2; i <= n; ++i)
    {
        d[i] = -1;
        nxt[i] = nxt[0];
        nxt[0] = i;
    }
    q.push(1);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
            mark[y] = x;
        int p = 0;
        while (nxt[p])
        {
            int y = nxt[p];
            if (mark[y] == x)
                p = y;
            else
            {
                nxt[p] = nxt[y];
                d[y] = d[x] + 1;
                q.push(y);
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d ", d[i]);
}
