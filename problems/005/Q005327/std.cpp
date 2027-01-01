#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m;
char a[N][N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);

    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int t = 0;
            for (int x = -1; x <= 1; ++x)
                for (int y = -1; y <= 1; ++y)
                {
                    if (!x && !y)
                        continue;
                    if (a[i + x][j + y] == '#')
                        t += x && y ? 1 : 2;
                }
            printf("%d%c", a[i][j] == '#' ? -1 : t, j == m ? '\n' : ' ');
        }
    }
}
