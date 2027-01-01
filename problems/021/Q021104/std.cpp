#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
string s[N];
int p[N], last[N];
int main()
{
    int n, d, m;
    cin >> n >> d >> m;
    for (int i = 1; i <= n; ++i)
        cin >> s[i];
    for (int i = 1; i <= m; ++i)
        cin >> p[i];
    long long ans = 0;
    for (int r = 1; r <= d; ++r)
    {
        int l = 1, h = r;
        for (int i = 1; i < m; ++i)
        {
            int x = p[i], y = p[i + 1];
            if (s[x][d - r] != s[y][d - r])
                last[i] = r;
            int j = last[i];
            if (j && s[x][d - j] > s[y][d - j])
                l = max(l, j + 1);
            if (x > y)
                h = min(h, j);
        }
        ans += max(0, h - l + 1);
    }
    cout << ans << "\n";
}
