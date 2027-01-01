#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
struct edge
{
    int y, t;
};
vector<edge> v[N];
int f[N][3];
void dfs(int x, int fa)
{
    for (auto e : v[x])
    {
        int y = e.y;
        if (y == fa)
            continue;
        dfs(y, x);
        for (int i = 0; i < 3; ++i)
        {
            int sum = 0;
            for (int j = 0; j < 3; ++j)
                if ((i != j) == e.t)
                    sum = (sum + f[y][j]) % mod;
            f[x][i] = 1LL * f[x][i] * sum % mod;
        }
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        char s[5];
        scanf("%s", s);
        for (int j = 0; j < 3; ++j)
            f[i][j] = s[j] - '0';
    }
    for (int i = 1; i < n; ++i)
    {
        int x, y, t;
        scanf("%d%d%d", &x, &y, &t);
        v[x].push_back({y, t});
        v[y].push_back({x, t});
    }
    dfs(1, 0);
    cout << ((f[1][0] + f[1][1]) % mod + f[1][2]) % mod;
}
