#include <bits/stdc++.h>
using namespace std;
const int N = (1 << 18) + 10;
int a[N];
int main()
{
    int n, h;
    cin >> n >> h;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ans += 1LL * a[i] * (h + 1);
    }
    sort(a + 1, a + n + 1, greater<int>());
    int k = (1 << (h + 1)) - n;
    for (int i = 1; i <= k; ++i)
        ans -= a[i];
    int cnt = k;
    if (k < n)
        while (cnt && a[cnt] == a[k + 1])
            cnt--;
    cout << ans << " " << cnt;
}
