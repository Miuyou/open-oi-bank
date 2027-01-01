#include <bits/stdc++.h>
using namespace std;
int a, b, c, v[105][105][105];
int dx[] = {1, -1, 0, 0, 0, 0};
int dy[] = {0, 0, 1, -1, 0, 0};
int dz[] = {0, 0, 0, 0, 1, -1};

bool inside(int i, int j, int k)
{
    return i >= 1 && i <= a && j >= 1 && j <= b && k >= 1 && k <= c;
}
bool peak(int i, int j, int k)
{
    if (!inside(i, j, k))
        return false;
    for (int t = 0; t < 6; ++t)
    {
        int x = i + dx[t], y = j + dy[t], z = k + dz[t];
        if (inside(x, y, z) && v[x][y][z] >= v[i][j][k])
            return false;
    }
    return true;
}
int nearby(int i, int j, int k)
{
    int cnt = peak(i, j, k);
    for (int t = 0; t < 6; ++t)
        cnt += peak(i + dx[t], j + dy[t], k + dz[t]);
    return cnt;
}
int main()
{
    int q, ans = 0;
    cin >> a >> b >> c >> q;
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
        {
            for (int k = 1; k <= c; ++k)
                scanf("%d", &v[i][j][k]);
        }
    }
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
        {
            for (int k = 1; k <= c; ++k)
                ans += peak(i, j, k);
        }
    }
    while (q--)
    {
        int i, j, k, x;
        scanf("%d%d%d%d", &i, &j, &k, &x);
        ans -= nearby(i, j, k);
        v[i][j][k] = x;
        ans += nearby(i, j, k);
        printf("%d\n", ans);
    }
}
