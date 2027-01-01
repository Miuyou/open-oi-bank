#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long c, w = 0;
        int m, cnt = 0;
        bool open = true;
        cin >> c >> m;
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            if (open && w + x <= c)
            {
                w += x;
                ++cnt;
            }
            else
                open = false;
        }
        cout << cnt << ' ' << w << '\n';
    }
}
