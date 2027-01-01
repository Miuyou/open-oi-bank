#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
int x[M], y[M], c[M], f[M], deg[N];
long long b[N];
vector<int> v[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &b[i]);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d%d", &x[i], &y[i], &c[i], &f[i]);
        if (f[i] == -1)
        {
            v[x[i]].push_back(i);
            v[y[i]].push_back(i);
            ++deg[x[i]];
            ++deg[y[i]];
        }
        else
        {
            b[x[i]] -= f[i];
            b[y[i]] += f[i];
        }
    }
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        if (deg[i] == 1)
            q.push(i);
    }
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        if (!deg[u])
            continue;
        for (int i : v[u])
        {
            if (f[i] != -1)
                continue;
            long long z = x[i] == u ? b[u] : -b[u];
            if (z < 0 || z > c[i])
            {
                cout << "NO";
                return 0;
            }
            f[i] = z;
            b[x[i]] -= z;
            b[y[i]] += z;
            int w = x[i] + y[i] - u;
            --deg[u];
            if (--deg[w] == 1)
                q.push(w);
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (b[i])
        {
            cout << "NO";
            return 0;
        }
    }
    cout << "YES\n";
    for (int i = 1; i <= m; ++i)
        printf("%d%c", f[i], i == m ? '\n' : ' ');
}
