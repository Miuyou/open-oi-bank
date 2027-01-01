#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10, M = 300000 + 10;
int head[N], nxt[M], to[M], pos[M];
int a[N], b[N], p[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        nxt[i] = head[x];
        head[x] = i;
        to[i] = y;
        a[x + 1]++;
        pos[i] = b[y + 1];
        b[y + 1]++;
    }
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    a[1] = b[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        a[i + 1] += a[i];
        b[i + 1] += b[i];
    }
    for (int t = 1; t <= n; ++t)
    {
        int x = p[t];
        cout << a[x] << " " << a[x + 1] << " " << b[x] << " " << b[x + 1] << "\n";
        int k = a[x + 1];
        for (int i = head[x]; i; i = nxt[i])
        {
            --k;
            cout << i << " " << k << " " << b[to[i]] + pos[i] << "\n";
        }
    }
}
