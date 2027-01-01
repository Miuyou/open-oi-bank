#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
int w[N][N], d[N];
bool vis[N];
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            scanf("%d", &w[i][j]);
            if (i < j && w[i][j] < 0)
                ans -= w[i][j];
        }
        d[i] = INT_MAX;
    }
    d[1] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = 0;
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j] && (!x || d[j] < d[x]))
                x = j;
        }
        vis[x] = true;
        ans += d[x];
        for (int j = 1; j <= n; ++j)
        {
            if (!vis[j])
                d[j] = min(d[j], w[x][j]);
        }
    }
    cout << ans;
}
