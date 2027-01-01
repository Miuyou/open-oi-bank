#include <bits/stdc++.h>
using namespace std;
int a[1000010];
int main()
{
    int n, k, p = 0, c = 0;
    long long t = 0, ans = LLONG_MAX;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        t += a[i];
        if (i > k)
            t -= a[i - k];
        if (i < k)
            continue;
        if (t < ans)
        {
            p = i - k + 1;
            ans = t;
            c = 0;
        }
        c += t == ans;
    }
    cout << ans << " " << p << " " << c;
}
