#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, nxt[N], mark[N];
vector<int> v[N];
queue<int> q;
int main()
{
    scanf("%d%d", &n, &m);
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    for (int i = 1; i <= n; ++i)
        nxt[i - 1] = i;
    int ans = -1;
    while (nxt[0])
    {
        ++ans;
        q.push(nxt[0]);
        nxt[0] = nxt[nxt[0]];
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
                    q.push(y);
                    nxt[p] = nxt[y];
                }
            }
        }
    }
    cout << ans;
}
