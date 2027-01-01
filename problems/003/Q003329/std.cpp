#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1LL << 60;
vector<int> v[N];
int a[N];
char s[N];
long long f[N][2];
void dfs(int x, int fa)
{
    f[x][0] = (s[x] == '1' ? inf : 0);
    f[x][1] = (s[x] == '0' ? inf : a[x]);
    for (auto y : v[x])
    {
        if (y == fa)
            continue;
        dfs(y, x);
        f[x][0] = min(inf, f[x][0] + f[y][1]);
        f[x][1] = min(inf, f[x][1] + min(f[y][0], f[y][1]));
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    cin >> (s + 1);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    long long ans = min(f[1][0], f[1][1]);
    if (ans == inf)
        cout << -1;
    else
        cout << ans;
}
