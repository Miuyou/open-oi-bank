#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int a[N];
long long s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1, greater<int>());
    for (int i = 1; i <= n; ++i)
        s[i] = s[i - 1] + a[i];
    while (q--)
    {
        int k, t;
        scanf("%d%d", &k, &t);
        long long ans = s[n];
        for (int i = k; i <= n; i += k)
            ans -= s[i] - s[i - t];
        printf("%lld\n", ans);
    }
}
