#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, k, ans = 0;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        int p = 0;
        for (int j = 1; j <= m; ++j)
        {
            char c;
            cin >> c;
            if (c == 'X')
            {
                if (p)
                    ans += max(0, j - p - k);
                p = j;
            }
        }
    }
    cout << ans;
}
