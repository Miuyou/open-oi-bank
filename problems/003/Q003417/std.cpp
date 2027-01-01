#include <bits/stdc++.h>
using namespace std;
const int M = 2520;
int id[M + 1], v[48], nxt[48][10], a[20];
long long f[19][48][M];
bool vis[19][48][M];
long long dfs(int i, int h, int r, bool lim)
{
    if (!i)
        return r % v[h] == 0;
    if (!lim && vis[i][h][r])
        return f[i][h][r];
    long long ans = 0;
    int hi = lim ? a[i] : 9;
    for (int x = 0; x <= hi; ++x)
        ans += dfs(i - 1, nxt[h][x], (r * 10 + x) % M, lim && x == hi);
    if (!lim)
    {
        vis[i][h][r] = true;
        f[i][h][r] = ans;
    }
    return ans;
}
long long calc(long long n)
{
    int k = 0;
    while (n)
    {
        a[++k] = n % 10;
        n /= 10;
    }
    return dfs(k, id[1], 0, 1);
}
int main()
{
    long long l, r;
    cin >> l >> r;
    int m = 0;
    for (int x = 1; x <= M; ++x)
    {
        if (M % x == 0)
        {
            id[x] = m;
            v[m++] = x;
        }
    }
    for (int i = 0; i < m; ++i)
    {
        nxt[i][0] = i;
        for (int x = 1; x <= 9; ++x)
            nxt[i][x] = id[lcm(v[i], x)];
    }
    cout << calc(r) - calc(l - 1);
}
