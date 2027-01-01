#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int sz[N], f[18][N];
void dfs(int x)
{
    sz[x] = 1;
    for (auto y : v[x])
    {
        dfs(y);
        sz[x] += sz[y];
        if (sz[y] > sz[f[0][x]])
            f[0][x] = y;
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        v[x].push_back(i);
    }
    dfs(1);
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = i;
        for (int j = 17; j >= 0; --j)
        {
            int y = f[j][x];
            if (2 * sz[y] > sz[i])
                x = y;
        }
        printf("%d%c", x, i == n ? '\n' : ' ');
    }
}
