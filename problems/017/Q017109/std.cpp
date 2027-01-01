#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
char s[N], p[510];
int f[N][26], d[510];
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1) >> (p + 1);
    for (int i = 1; i < m; ++i)
        cin >> d[i];
    fill(f[n + 1], f[n + 1] + 26, n + 1);
    for (int i = n; i >= 1; --i)
    {
        copy(f[i + 1], f[i + 1] + 26, f[i]);
        f[i][s[i] - 'a'] = i;
    }
    int ans = n + 1, cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] != p[1])
            continue;
        int x = i;
        for (int j = 1; j < m && x <= n; ++j)
        {
            x += d[j];
            if (x <= n)
                x = f[x][p[j + 1] - 'a'];
        }
        if (x > n)
            continue;
        int len = x - i + 1;
        if (len < ans)
            ans = len, cnt = 1;
        else if (len == ans)
            ++cnt;
    }
    cout << (cnt ? ans : -1) << " " << cnt;
}
