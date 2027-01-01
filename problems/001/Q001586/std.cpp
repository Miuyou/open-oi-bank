#include <bits/stdc++.h>
using namespace std;
int a[5010];
int main()
{
    int n;
    long long s, ans = 0, cnt = 0;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    for (int i = 1; i + 2 <= n; ++i)
    {
        int l = i + 1, r = n;
        while (l < r)
        {
            long long t = 1LL * a[i] + a[l] + a[r];
            if (t < s)
                ++l;
            else if (t > s)
                --r;
            else
            {
                if (i == 1 || a[i] != a[i - 1])
                    ++cnt;
                if (a[l] == a[r])
                {
                    ans += 1LL * (r - l + 1) * (r - l) / 2;
                    break;
                }
                int x = l, y = r;
                while (a[l] == a[x])
                    ++l;
                while (a[r] == a[y])
                    --r;
                ans += 1LL * (l - x) * (y - r);
            }
        }
    }
    cout << ans << " " << cnt;
}
