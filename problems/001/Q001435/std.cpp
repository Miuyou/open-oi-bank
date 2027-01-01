#include <bits/stdc++.h>
using namespace std;
string a[3010];
int main()
{
    int n, m;
    long long ans = 0;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int j = 0; j < m; ++j)
    {
        int p = n - 1;
        for (int i = n - 1; i >= 0; --i)
        {
            if (a[i][j] == '#')
                p = i - 1;
            else if (a[i][j] != '.')
            {
                ans += p - i;
                char c = a[i][j];
                a[i][j] = '.';
                a[p--][j] = c;
            }
        }
    }
    cout << ans << "\n";
    for (int i = 0; i < n; ++i)
        cout << a[i] << "\n";
}
