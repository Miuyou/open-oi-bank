#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
string s[N];
int a[N], b[N], p[N], pos[N];
int main()
{
    int n, d, m;
    cin >> n >> d >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        a[i] = i;
    }
    for (int i = 1; i <= m; ++i)
        cin >> p[i];
    int ans = 0;
    for (int j = d - 1; j >= 0; --j)
    {
        int cnt[11] = {};
        for (int i = 1; i <= n; ++i)
            ++cnt[s[i][j] - '0' + 1];
        for (int i = 1; i < 10; ++i)
            cnt[i] += cnt[i - 1];
        for (int i = 1; i <= n; ++i)
        {
            int x = a[i];
            b[++cnt[s[x][j] - '0']] = x;
        }
        for (int i = 1; i <= n; ++i)
        {
            a[i] = b[i];
            pos[a[i]] = i;
        }
        bool ok = true;
        for (int i = 2; i <= m; ++i)
            if (pos[p[i - 1]] > pos[p[i]])
                ok = false;
        ans += ok;
    }
    cout << ans << "\n";
}
