#include <bits/stdc++.h>
using namespace std;
string a[305];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
        {
            int cnt[4][4] = {};
            for (int k = 0; k < m; ++k)
            {
                int x = a[i][k] - 'A', y = a[j][k] - 'A';
                if (x == y)
                    continue;
                ans += cnt[y][x];
                cnt[x][y]++;
            }
        }
    cout << ans;
}
