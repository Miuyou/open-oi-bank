#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
const int mod = 1000000007;
int dis[N], f[N], a[3], b[3];
int main()
{
    int m, s, t;
    cin >> m >> s >> t;
    for (int i = 1; i <= 2; ++i)
        cin >> a[i] >> b[i];
    fill(dis, dis + m, -1);
    queue<int> q;
    dis[s] = 0;
    f[s] = 1;
    q.push(s);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i = 1; i <= 2; ++i)
        {
            int y = (1LL * a[i] * x + b[i]) % m;
            if (y < 0)
                y += m;
            if (dis[y] == -1)
            {
                dis[y] = dis[x] + 1;
                q.push(y);
            }
            if (dis[y] == dis[x] + 1)
            {
                f[y] += f[x];
                if (f[y] >= mod)
                    f[y] -= mod;
            }
        }
    }
    cout << dis[t] << ' ' << f[t];
}
