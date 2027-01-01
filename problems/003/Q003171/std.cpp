#include <bits/stdc++.h>
using namespace std;
int cnt[1000010], pos[1000010];
int main()
{
    int n, b;
    cin >> n >> b;
    int r = 0, x = 0, y = 0;
    long long ans = 0;
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        r = (1LL * r * b + 1) % n;
        if (!x && cnt[r])
        {
            x = i - pos[r];
            y = pos[r];
        }
        ans += cnt[r];
        ++cnt[r];
        pos[r] = i;
    }
    cout << ans << " " << x << " " << y << "\n";
}
