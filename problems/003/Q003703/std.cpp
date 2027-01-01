#include <bits/stdc++.h>
using namespace std;
const int N = 360000 + 10;
vector<int> v[N];
int dfn[N], low[N], id[N], st[N];
int tim, top, cnt;
void dfs(int x)
{
    dfn[x] = low[x] = ++tim;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!id[y])
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    if (dfn[x] != low[x])
        return;
    cnt++;
    while (true)
    {
        int y = st[top--];
        id[y] = cnt;
        if (y == x)
            break;
    }
}
void ban(int x, int y)
{
    v[x].push_back(y ^ 1);
    v[y].push_back(x ^ 1);
}
bool solve(int n)
{
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[2 * i] == id[2 * i + 1])
            return false;
    }
    return true;
}
const int M = 310;
char a[M][M];
vector<int> choices[M][M];
int dx[4] = {0, 0, -1, 1}, dy[4] = {-1, 1, 0, 0};
int main()
{
    int n, m, tot = 0, white = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%s", a[i] + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (a[i][j] == 'W')
                white++;
            if (a[i][j] != 'B')
                continue;
            for (int k = 0; k < 4; ++k)
            {
                int x = i + dx[k], y = j + dy[k], z = 2 * (tot + 1) + k;
                if (a[x][y] != 'W')
                    ban(z, z);
                else
                    choices[x][y].push_back(z);
            }
            tot += 2;
        }
    }
    if (tot != white)
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            for (int x : choices[i][j])
            {
                for (int y : choices[i][j])
                {
                    if (x < y)
                        ban(x, y);
                }
            }
        }
    }
    cout << (solve(tot) ? "YES" : "NO");
}
