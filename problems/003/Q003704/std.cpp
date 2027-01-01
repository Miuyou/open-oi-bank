#include <bits/stdc++.h>
using namespace std;
const int N = 2400 + 10;
vector<int> v[N];
bool reach[N][N];
void dfs(int s, int x)
{
    reach[s][x] = true;
    for (int y : v[x])
    {
        if (!reach[s][y])
            dfs(s, y);
    }
}
bool ok(int x, int y)
{
    return !reach[x][x ^ 1] && !reach[x][y ^ 1] && !reach[y][x ^ 1] && !reach[y][y ^ 1];
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, a, y, b;
        scanf("%d%d%d%d", &x, &a, &y, &b);
        int u = 2 * x + a, z = 2 * y + b;
        v[u].push_back(z ^ 1);
        v[z].push_back(u ^ 1);
    }
    for (int i = 2; i <= 2 * n + 1; ++i)
        dfs(i, i);
    for (int i = 1; i <= n; ++i)
    {
        int x = i * 2;
        if (reach[x][x + 1] && reach[x + 1][x])
        {
            cout << "NO";
            return 0;
        }
    }
    int a = 0, b = 0, c = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = i + 1; j <= n; ++j)
        {
            int x = i * 2, y = j * 2;
            bool same = ok(x, y) || ok(x + 1, y + 1);
            bool diff = ok(x + 1, y) || ok(x, y + 1);
            if (!diff)
                a++;
            else if (!same)
                b++;
            else
                c++;
        }
    }
    cout << a << " " << b << " " << c;
}
