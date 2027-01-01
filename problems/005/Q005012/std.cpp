#include <bits/stdc++.h>
using namespace std;
int a[200010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long c = 0, s = 0, ans = 0, d = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] == i)
        {
            ans += c;
            d += c * i - s;
            ++c;
            s += i;
        }
        else if (a[i] > i && a[a[i]] == i)
        {
            ++ans;
            d += a[i] - i;
        }
    }
    cout << ans << " " << d;
}
