#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m, x, l = 1;
    cin >> n >> m >> x;
    int r = m;
    for (int i = 2; i <= n; ++i)
    {
        int y;
        cin >> y;
        if (y < x)
            r = x - 1;
        else
            l = x + 1;
        if (y < l || y > r)
        {
            puts("0");
            return 0;
        }
        x = y;
    }
    cout << r - l;
}
