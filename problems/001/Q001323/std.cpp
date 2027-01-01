#include <bits/stdc++.h>
using namespace std;
int main()
{
    int m;
    scanf("%d", &m);
    int i = 1, cnt = 0;
    while (i <= m)
    {
        int t;
        scanf("%d", &t);
        if (t < 1 || t > 3 || m - i < t)
        {
            cout << "BAD " << i;
            return 0;
        }
        for (int j = 1; j <= t; ++j)
        {
            int x;
            scanf("%d", &x);
        }
        ++cnt;
        i += t + 1;
    }
    cout << "OK " << cnt << ' ' << 4 * cnt;
}
