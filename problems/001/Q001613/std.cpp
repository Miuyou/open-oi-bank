#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n;
    long long h, c;
    cin >> n >> h >> c;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    int j = 0, ans = 0;
    long long p = 0;
    while (p + c < h)
    {
        while (j < n && a[j + 1] <= p + c)
            ++j;
        if (a[j] == p)
        {
            cout << -1;
            return 0;
        }
        p = a[j];
        ++ans;
    }
    cout << ans;
}
