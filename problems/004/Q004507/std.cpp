#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
char ans[N][N];
int a[N], p[N];
bool cmp(int x, int y)
{
    return a[x] < a[y];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
        ans[i][i] = '-';
    }
    for (int i = 1; i <= n; ++i)
    {
        sort(p + i, p + n + 1, cmp);
        int x = p[i];
        if (a[x] < 0 || a[x] > n - i)
        {
            cout << -1;
            return 0;
        }
        for (int j = i + 1; j <= n; ++j)
        {
            int y = p[j];
            if (j - i <= a[x])
            {
                ans[x][y] = 'W';
                ans[y][x] = 'L';
            }
            else
            {
                ans[x][y] = 'L';
                ans[y][x] = 'W';
                a[y]--;
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] + 1 << "\n";
}
