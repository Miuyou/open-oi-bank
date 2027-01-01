#include <bits/stdc++.h>
using namespace std;
string a[405];
int main()
{
    int n, m, ans = 0;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            for (int k = 1; i + k < n && j + k < m; ++k)
            {
                if (a[i][j] == a[i + k][j])
                    continue;
                if (a[i][j] == a[i + k][j + k] && a[i + k][j] == a[i][j + k])
                    ans++;
            }
    cout << ans;
}
