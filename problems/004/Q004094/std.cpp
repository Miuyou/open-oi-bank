#include <bits/stdc++.h>
using namespace std;
const int N = 610;
int a[N], b[N], w[N][N], p[N];
bool r[N], c[N];
long long z[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (x)
            p[x] = i;
        else
        {
            q.push(i);
            r[i] = true;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
            scanf("%d", &w[i][j]);
    }
    while (!q.empty())
    {
        int i = q.front();
        q.pop();
        for (int j = 1; j <= n; ++j)
        {
            if (c[j] || a[i] + b[j] != w[i][j])
                continue;
            c[j] = true;
            if (!p[j])
            {
                cout << "READY";
                return 0;
            }
            r[p[j]] = true;
            q.push(p[j]);
        }
    }
    long long ans = 1LL << 60;
    for (int j = 1; j <= n; ++j)
    {
        if (c[j])
            continue;
        z[j] = 1LL << 60;
        for (int i = 1; i <= n; ++i)
        {
            if (r[i])
                z[j] = min(z[j], 1LL * a[i] + b[j] - w[i][j]);
        }
        ans = min(ans, z[j]);
    }
    cout << ans << "\n";
    for (int j = 1; j <= n; ++j)
        cout << (!c[j] && z[j] == ans);
}
