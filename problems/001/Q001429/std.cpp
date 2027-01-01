#include <bits/stdc++.h>
using namespace std;
string a[125];
int main()
{
    int n, m, ans[2] = {};
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int k = 1; k < min(n, m); ++k)
        for (int i = 0; i + k < n; ++i)
            for (int j = 0; j + k < m; ++j)
                for (int t = 0; t < k; ++t)
                    if (a[i][j + t] == '*' && a[i + t][j + k] == '*' &&
                        a[i + k][j + k - t] == '*' && a[i + k - t][j] == '*')
                        ans[t != 0]++;
    cout << ans[0] << " " << ans[1];
}
