#include <bits/stdc++.h>
using namespace std;
long long s[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        s[i] = s[i - 1] + x;
    }
    if (s[n] % 3)
    {
        cout << 0;
        return 0;
    }
    long long v = s[n] / 3, c = 0, ans = 0;
    for (int i = 1; i < n; ++i)
    {
        if (s[i] == v * 2)
            ans += c;
        if (s[i] == v)
            ++c;
    }
    cout << ans;
}
