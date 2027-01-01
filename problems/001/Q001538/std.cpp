#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
long long a[N], mn[N], mx[N];
bool used[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    long long l = *min_element(a + 1, a + n + 1), r = *max_element(a + 1, a + n + 1);
    if (l == r)
    {
        cout << 0 << " " << l << " " << r;
        return 0;
    }
    long long w = (r - l + n - 2) / (n - 1);
    for (int i = 1; i <= n; ++i)
    {
        int j = (a[i] - l) / w;
        if (!used[j])
        {
            used[j] = true;
            mn[j] = mx[j] = a[i];
        }
        else
        {
            mn[j] = min(mn[j], a[i]);
            mx[j] = max(mx[j], a[i]);
        }
    }
    long long last = mx[0], ans = 0, x = 0;
    for (int i = 1; i < n; ++i)
    {
        if (!used[i])
            continue;
        if (mn[i] - last > ans)
            ans = mn[i] - last, x = last;
        last = mx[i];
    }
    cout << ans << " " << x << " " << x + ans;
}
