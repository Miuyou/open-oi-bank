#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
int n;
long long f[N][3];
vector<int> v[N];
void dfs(int x, int fa)
{
    long long add = inf;
    for (int y : v[x])
        if (y != fa)
        {
            dfs(y, x);
            long long w = min(f[y][0], f[y][1]);
            f[x][0] += min(w, f[y][2]);
            f[x][1] += w;
            f[x][2] = min(inf, f[x][2] + f[y][1]);
            add = min(add, f[y][0] - w);
        }
    f[x][1] += add;
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &f[i][0]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    cout << min(f[1][0], f[1][1]);
}
