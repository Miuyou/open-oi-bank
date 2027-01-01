#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, s = 0;
    string a;
    cin >> n >> a;
    for (int i = 1; i <= n; ++i)
        if (a[i - 1] == '1')
            s ^= i;
    int ans = 0, x = 0, y = 0;
    for (int i = 1; i <= n; ++i)
        if (a[i - 1] == '1' && (i ^ s) < i)
        {
            ++ans;
            if (!x)
                x = i, y = i ^ s;
        }
    cout << ans << " " << x << " " << y;
}
