#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b, k;
    cin >> a >> b >> k;
    for (int x = 0; x <= 1; ++x)
    {
        int u = (k + 2 - x) / 2, v = k + 1 - u;
        if (u > a || v > b || (!u && a) || (!v && b))
            continue;
        for (int i = 0; i <= k; ++i)
        {
            if ((x + i) % 2)
                cout << string(1 + (i + 2 > k ? b - v : 0), '1');
            else
                cout << string(1 + (i < 2 ? a - u : 0), '0');
        }
        return 0;
    }
    cout << -1;
}
