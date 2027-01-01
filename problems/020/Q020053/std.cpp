#include <bits/stdc++.h>
using namespace std;
const int B = 30;
int a[B], pos[B];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        for (int j = B - 1; j >= 0; --j)
        {
            if (!(x >> j & 1))
                continue;
            if (a[j])
                x ^= a[j];
            else
            {
                a[j] = x;
                pos[j] = i;
                break;
            }
        }
    }
    while (q--)
    {
        int x, ans = 0;
        cin >> x;
        for (int j = B - 1; j >= 0; --j)
        {
            if (!(x >> j & 1))
                continue;
            if (!a[j])
            {
                ans = -1;
                break;
            }
            x ^= a[j];
            ans = max(ans, pos[j]);
        }
        cout << ans << "\n";
    }
}
