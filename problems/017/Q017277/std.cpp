#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
int q[N], d[N], f[N];
bool vis[N];
int main()
{
    int n, m;
    cin >> n >> m;
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        v[y].push_back(x);
    }
    int l = 1, r = 1;
    q[1] = n;
    vis[n] = 1;
    while (l <= r)
    {
        int y = q[l++];
        for (int x : v[y])
        {
            ++d[x];
            if (!vis[x])
            {
                vis[x] = 1;
                q[++r] = x;
            }
        }
    }
    fill(f + 1, f + n + 1, -1);
    f[n] = 0;
    l = r = 1;
    while (l <= r)
    {
        int y = q[l++];
        for (int x : v[y])
            if (d[x] == 1)
            {
                f[x] = f[y] + 1;
                q[++r] = x;
            }
    }
    for (int i = 1; i <= n; ++i)
        cout << f[i] << " ";
}
