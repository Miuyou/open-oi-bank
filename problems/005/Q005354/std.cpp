#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, c[N], d[2][N];
vector<int> v[N];
void bfs(int k)
{
    queue<int> q;
    for (int i = 1; i <= n; ++i)
        if (c[i] == k)
        {
            d[k][i] = 0;
            q.push(i);
        }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
            if (d[k][y] == -1)
            {
                d[k][y] = d[k][x] + 1;
                q.push(y);
            }
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        if (i >= a + 1)
            v[i - a].push_back(i);
        if (i + a <= n)
            v[i + a].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    memset(d, -1, sizeof(d));
    bfs(0);
    bfs(1);
    for (int i = 1; i <= n; ++i)
        printf("%d ", d[c[i] ^ 1][i]);
}
