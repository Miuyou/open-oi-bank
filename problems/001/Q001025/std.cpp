#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, ans = 0;
    bool ok = true;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        char c;
        cin >> c;
        if (c == 'E')
            ok = false;
        if (ok && c == 'P')
            ++ans;
    }
    cout << (ok ? ans : 0) << ' ' << ans;
}
