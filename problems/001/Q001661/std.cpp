#include <bits/stdc++.h>
using namespace std;
int x[300010], y[300010];
int main()
{
    int n, m, u = 0, v = 0;
    string a, b;
    cin >> n >> m >> a >> b;
    for (int i = 0; i < n; ++i)
        if (a[i] == '1')
            x[++u] = i + 1;
    for (int j = 0; j < m; ++j)
        if (b[j] == '1')
            y[++v] = j + 1;
    if (u % 2 != v % 2)
    {
        cout << -1;
        return 0;
    }
    cout << max(u, v) << "\n";
    for (int i = 1; i <= max(u, v); ++i)
        printf("%d %d\n", i <= u ? x[i] : 1, i <= v ? y[i] : 1);
}
