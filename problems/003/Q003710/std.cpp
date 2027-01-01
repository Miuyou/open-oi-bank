#include <bits/stdc++.h>
using namespace std;
const int N = 2510;
vector<int> v[N];
int mat[N], vis[N], tim;
bool dfs(int x)
{
    for (int y : v[x])
    {
        if (vis[y] == tim)
            continue;
        vis[y] = tim;
        if (!mat[y] || dfs(mat[y]))
        {
            mat[y] = x;
            return true;
        }
    }
    return false;
}
int match(int n)
{
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++tim;
        if (dfs(i))
            ++ans;
    }
    return ans;
}
char s[55][55];
int dx[] = {0, 0, 1, -1};
int dy[] = {1, -1, 0, 0};
int main()
{
    int n, m;
    long long a, b;
    cin >> n >> m >> a >> b;
    for (int i = 1; i <= n; ++i)
        cin >> (s[i] + 1);
    int c = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            if (s[i][j] != '#')
                continue;
            c++;
            if ((i + j) % 2 == 0)
                continue;
            for (int k = 0; k < 4; ++k)
            {
                int x = i + dx[k], y = j + dy[k];
                if (s[x][y] == '#')
                    v[(i - 1) * m + j].push_back((x - 1) * m + y);
            }
        }
    }
    int t = 0;
    if (b <= 2 * a)
        t = match(n * m);
    cout << a * c + (b - 2 * a) * t << " " << c - t;
}
