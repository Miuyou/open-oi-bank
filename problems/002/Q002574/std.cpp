#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
int a[N][N], b[N][N], s[N][N], q[N], n, m, h, w;
void work(int d)
{
    for (int i = 1; i <= n; ++i)
    {
        int l = 1, r = 0;
        for (int j = 1; j <= m; ++j)
        {
            while (l <= r && q[l] <= j - w)
                l++;
            while (l <= r && d * a[i][q[r]] <= d * a[i][j])
                r--;
            q[++r] = j;
            if (j >= w)
                b[i][j] = d * a[i][q[l]];
        }
    }
    for (int j = w; j <= m; ++j)
    {
        int l = 1, r = 0;
        for (int i = 1; i <= n; ++i)
        {
            while (l <= r && q[l] <= i - h)
                l++;
            while (l <= r && b[q[r]][j] <= b[i][j])
                r--;
            q[++r] = i;
            if (i >= h)
                s[i][j] += b[q[l]][j];
        }
    }
}
int main()
{
    cin >> n >> m >> h >> w;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            scanf("%d", &a[i][j]);
    }
    work(1);
    work(-1);
    int ans = INT_MAX, cnt = 0;
    for (int i = h; i <= n; ++i)
    {
        for (int j = w; j <= m; ++j)
        {
            if (s[i][j] < ans)
            {
                ans = s[i][j];
                cnt = 1;
            }
            else if (s[i][j] == ans)
                cnt++;
        }
    }
    cout << ans << " " << cnt;
}
