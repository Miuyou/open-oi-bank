#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, mx, cnt = 1, l = 1, r = 1;
    cin >> n >> mx;
    for (int i = 2; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (x > mx)
        {
            mx = x;
            cnt = 1;
            l = r = i;
        }
        else if (x == mx)
        {
            ++cnt;
            r = i;
        }
    }
    cout << mx << ' ' << cnt << ' ' << l << ' ' << r;
}
