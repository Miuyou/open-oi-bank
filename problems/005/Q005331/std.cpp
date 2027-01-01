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

    int u = n, d = 1, l = m, r = 1;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (a[i][j] == '#')
            {
                u = min(u, i);
                d = max(d, i);
                l = min(l, j);
                r = max(r, j);
            }
    for (int i = u; i <= d; ++i)
        for (int j = l; j <= r; ++j)
            if (a[i][j] == '.')
            {
                cout << i << " " << j;
                return 0;
            }
}
