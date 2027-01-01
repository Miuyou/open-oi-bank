#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
char s[N], p[N];
int r[N], ans[N];
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1) >> (p + 1);
    r[m + 1] = n + 1;
    int i = n;
    for (int j = m; j >= 1; --j)
    {
        while (i && s[i] != p[j])
            --i;
        if (!i)
            break;
        r[j] = i--;
    }
    int j = 1;
    bool used = 0;
    for (i = 1; i <= n && j <= m; ++i)
    {
        if (s[i] != p[j])
        {
            if (used || i >= r[j + 1])
                continue;
            used = 1;
        }
        ans[j++] = i;
    }
    if (j <= m)
        cout << -1;
    else
        for (i = 1; i <= m; ++i)
            cout << ans[i] << " ";
}
