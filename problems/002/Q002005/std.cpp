#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int a[200010], dis[200010];
bool used[N];
int main()
{
    int n, s, v = 0;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    vector<vector<int>> g(v + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int x = a[i]; x > 1;)
        {
            int d = lp[x];
            g[d].push_back(i);
            while (x % d == 0)
                x /= d;
        }
    }
    fill(dis + 1, dis + n + 1, -1);
    queue<int> q;
    dis[s] = 0;
    q.push(s);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int x = a[u]; x > 1;)
        {
            int d = lp[x];
            while (x % d == 0)
                x /= d;
            if (used[d])
                continue;
            used[d] = true;
            for (int y : g[d])
            {
                if (dis[y] != -1)
                    continue;
                dis[y] = dis[u] + 1;
                q.push(y);
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", dis[i], i == n ? '\n' : ' ');
}
