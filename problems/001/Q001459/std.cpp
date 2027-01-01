#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, l = 0, r;
    cin >> n >> r;
    for (int i = 2; i <= n; ++i)
    {
        int s, u;
        scanf("%d%d", &s, &u);
        int x = max(0, s - r), y = min(u, s - l);
        if (x > y)
        {
            cout << 0;
            return 0;
        }
        l = x;
        r = y;
    }
    cout << r - l + 1;
}
