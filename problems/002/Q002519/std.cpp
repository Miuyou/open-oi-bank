#include <bits/stdc++.h>
using namespace std;
int a[500010], p[500010];
int main()
{
    int n, m = 0;
    string s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
    {
        a[i] = i;
        if (s[i - 1] == '0')
            p[++m] = i;
    }
    if (m == 1)
    {
        cout << -1;
        return 0;
    }
    int i = 1;
    for (; i + 1 <= m && m - i + 1 != 3; i += 2)
        swap(a[p[i]], a[p[i + 1]]);
    if (i + 2 == m)
    {
        a[p[i]] = p[i + 1];
        a[p[i + 1]] = p[i + 2];
        a[p[i + 2]] = p[i];
    }
    for (int j = 1; j <= n; ++j)
        printf("%d%c", a[j], j == n ? '\n' : ' ');
}
