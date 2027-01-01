#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
pair<int, int> a[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int g = gcd(x, y);
        a[i] = {x / g, y / g};
    }
    sort(a + 1, a + n + 1);
    long long ans = 0;
    for (int l = 1, r; l <= n; l = r)
    {
        r = l + 1;
        while (r <= n && a[r] == a[l])
            ++r;
        ans += 1LL * (r - l) * (r - l - 1) / 2;
    }
    cout << ans;
}
