#include <bits/stdc++.h>
using namespace std;
long long a[31];
int main()
{
    int h;
    long long w;
    cin >> w >> h;
    for (int i = 0; i <= h; ++i)
        cin >> a[i];
    long long used = 0, ans = 0;
    for (int i = h; i >= 0; --i)
    {
        used = used * 2 + a[i];
        long long cap = w >> i;
        ans = max(ans, (used + cap - 1) / cap);
    }
    cout << ans;
}
