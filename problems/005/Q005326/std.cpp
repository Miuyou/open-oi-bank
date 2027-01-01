#include <bits/stdc++.h>
using namespace std;
const int N = 1010;
int h, w, dx[] = {1, -1, 0, 0}, dy[] = {0, 0, 1, -1};
char a[N][N];
int main()
{
    cin >> h >> w;
    for (int i = 1; i <= h; ++i)
        cin >> (a[i] + 1);
    int ans = 0;
    for (int i = 1; i <= h; ++i)
        for (int j = 1; j <= w; ++j)
        {
            if (a[i][j] != '#')
                continue;
            for (int k = 0; k < 4; ++k)
            {
                int x = i + dx[k], y = j + dy[k];
                if (a[x][y] != '#')
                    ans += k < 2 ? 2 : 1;
            }
        }
    cout << ans;
}
