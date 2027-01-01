#include <bits/stdc++.h>
using namespace std;
int h[205][205], red[205];

int main()
{
    int a, b, c;
    cin >> a >> b >> c;
    long long ans = 0;
    for (int i = 1; i <= a; ++i)
    {
        for (int j = 1; j <= b; ++j)
        {
            for (int k = 1; k <= c; ++k)
            {
                char x;
                cin >> x;
                if (x == '.')
                    continue;
                int t = ++h[j][k];
                ans += i - t;
                if (x == 'R')
                    ++red[t];
            }
        }
    }
    cout << ans << '\n';
    for (int i = 1; i <= a; ++i)
        cout << red[i] << ' ';
}
