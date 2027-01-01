#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, cnt = 0, first = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int l, r, t;
        cin >> l >> r >> t;
        bool a = l <= t && t < r, b = l < t && t <= r;
        if (a != b)
        {
            if (!first)
                first = i;
            ++cnt;
        }
    }
    cout << cnt << ' ' << first;
}
