#include <bits/stdc++.h>
using namespace std;
int n, a[15];
bool dfs(int left)
{
    int b = 0;
    for (int i = 0; i <= n; ++i)
        b += a[i] + 1 != a[i + 1];
    if (!b)
        return true;
    if (b > 3 * left)
        return false;
    for (int l = 1; l < n; ++l)
        for (int m = l + 1; m <= n; ++m)
            for (int r = m + 1; r <= n + 1; ++r)
            {
                rotate(a + l, a + m, a + r);
                if (dfs(left - 1))
                    return true;
                rotate(a + l, a + l + r - m, a + r);
            }
    return false;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    a[n + 1] = n + 1;
    for (int d = 0; d <= 4; ++d)
        if (dfs(d))
        {
            cout << d;
            return 0;
        }
    cout << "5+";
}
