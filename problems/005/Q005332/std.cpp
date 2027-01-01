#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int n, m;
char a[N][N];
bool ok[N][N], b[N][N];
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '.')
                for (int x = i - 1; x <= i + 1; ++x)
                    for (int y = j - 1; y <= j + 1; ++y)
                        b[x][y] = 1;
    int ans = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (!b[i][j])
            {
                ++ans;
                for (int x = i - 1; x <= i + 1; ++x)
                    for (int y = j - 1; y <= j + 1; ++y)
                        ok[x][y] = 1;
            }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (ok[i][j] != (a[i][j] == '#'))
            {
                puts("-1");
                return 0;
            }
    cout << ans;
}
