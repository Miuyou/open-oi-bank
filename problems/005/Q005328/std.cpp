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

    int x = 0, y = 0;
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= m; ++j)
        {
            int p = a[i][j] == '#', q = a[i][j + 1] == '#';
            int r = a[i + 1][j] == '#', s = a[i + 1][j + 1] == '#';
            int t = p + q + r + s;
            if (t == 1)
                x++;
            if (t == 3)
                y++;
            if (t == 2 && p == s)
                x += 2;
        }
    cout << x << " " << y;
}
