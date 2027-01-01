#include <bits/stdc++.h>
using namespace std;
char a[1510][1510];
void flip(int i, int j)
{
    a[i][j] = a[i][j] == '1' ? '0' : '1';
}
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%s", a[i] + 1);
    for (int i = 1; i < n; ++i)
        for (int j = 1; j < m; ++j)
            if (a[i][j] == '1')
            {
                flip(i, j);
                flip(i + 1, j);
                flip(i, j + 1);
                flip(i + 1, j + 1);
                ans++;
            }
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '1')
            {
                cout << -1;
                return 0;
            }
    cout << ans;
}
