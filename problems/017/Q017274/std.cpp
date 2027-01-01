#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int h[N], f[N][19];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> h[i];
        h[i + n] = h[i];
    }
    int m = n * 2, r = 1;
    long long sum = 0;
    for (int i = 1; i <= m; ++i)
    {
        r = max(r, i);
        while (r < m && sum + abs(h[r + 1] - h[r]) <= k)
        {
            sum += abs(h[r + 1] - h[r]);
            ++r;
        }
        f[i][0] = r + 1;
        if (i < r)
            sum -= abs(h[i + 1] - h[i]);
    }
    f[m + 1][0] = m + 1;
    for (int j = 1; j <= 18; ++j)
        for (int i = 1; i <= m + 1; ++i)
            f[i][j] = f[f[i][j - 1]][j - 1];
    int ans = n + 1, cnt = 0;
    for (int s = 1; s <= n; ++s)
    {
        int x = s, t = 1;
        for (int j = 18; j >= 0; --j)
            if (f[x][j] < s + n)
            {
                x = f[x][j];
                t += 1 << j;
            }
        if (t < ans)
            ans = t, cnt = 1;
        else if (t == ans)
            ++cnt;
    }
    cout << ans << " " << cnt;
}
