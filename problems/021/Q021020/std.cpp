#include <bits/stdc++.h>
using namespace std;
const int N = 20, M = 1 << 18;
int n, m, l, b[N], len[N], f[N][N], d[M];
int main()
{
    cin >> n >> m >> l;
    int start = 0, target = 0;
    for (int i = 1; i <= n; ++i)
    {
        string w;
        int s, t;
        cin >> w >> b[i] >> s >> t;
        len[i] = w.size();
        if (s)
            start |= 1 << (i - 1);
        if (t)
            target |= 1 << (i - 1);
    }
    for (int j = 1; j <= m; ++j)
        for (int i = 1; i <= n; ++i)
            cin >> f[j][i];
    fill(d, d + (1 << n), -1);
    queue<int> q;
    d[start] = 0;
    q.push(start);
    while (!q.empty())
    {
        int a = q.front();
        q.pop();
        if ((a & target) == a)
        {
            cout << d[a];
            return 0;
        }
        for (int j = 1; j <= m; ++j)
        {
            int z = 0;
            bool ok = true;
            for (int i = 1; i <= n; ++i)
            {
                if (!(a >> (i - 1) & 1))
                    continue;
                int x = f[j][i];
                if (b[x] != b[i] || len[x] > l)
                {
                    ok = false;
                    break;
                }
                z |= 1 << (x - 1);
            }
            if (ok && d[z] == -1)
            {
                d[z] = d[a] + 1;
                q.push(z);
            }
        }
    }
    cout << -1;
}
