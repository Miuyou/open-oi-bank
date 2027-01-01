#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N], b[N], f[N];
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d", &b[i]);
    if (m == 1)
    {
        cout << n;
        return 0;
    }
    for (int i = 1; i < n; ++i)
        a[i] = a[i + 1] - a[i];
    for (int i = 1; i < m; ++i)
        b[i] = b[i + 1] - b[i];
    for (int i = 2, j = 0; i < m; ++i)
    {
        while (j && b[i] != b[j + 1])
            j = f[j];
        if (b[i] == b[j + 1])
            j++;
        f[i] = j;
    }
    for (int i = 1, j = 0; i < n; ++i)
    {
        while (j && a[i] != b[j + 1])
            j = f[j];
        if (a[i] == b[j + 1])
            j++;
        if (j == m - 1)
        {
            ans++;
            j = f[j];
        }
    }
    cout << ans;
}
