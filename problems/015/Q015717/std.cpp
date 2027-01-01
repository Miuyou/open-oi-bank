#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N], d[N];
long long cnt[N][2];
int find(int x)
{
    if (fa[x] == x)
        return x;
    int p = fa[x];
    fa[x] = find(p);
    d[x] ^= d[p];
    return fa[x];
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        cnt[i][0] = 1;
    }
    long long same = 0, diff = 0;
    bool ok = true;
    while (m--)
    {
        int u, v, c;
        cin >> u >> v >> c;
        if (ok)
        {
            int x = find(u), y = find(v);
            int b = d[u] ^ d[v] ^ c;
            if (x == y)
            {
                if (b)
                    ok = false;
            }
            else
            {
                if (cnt[x][0] + cnt[x][1] < cnt[y][0] + cnt[y][1])
                    swap(x, y);
                if (b)
                    swap(cnt[y][0], cnt[y][1]);
                same += cnt[x][0] * cnt[y][0] + cnt[x][1] * cnt[y][1];
                diff += cnt[x][0] * cnt[y][1] + cnt[x][1] * cnt[y][0];
                cnt[x][0] += cnt[y][0];
                cnt[x][1] += cnt[y][1];
                fa[y] = x;
                d[y] = b;
            }
        }
        if (ok)
            cout << same << " " << diff << "\n";
        else
            cout << "-1 -1\n";
    }
}
