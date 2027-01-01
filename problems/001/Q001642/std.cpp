#include <bits/stdc++.h>
using namespace std;
int a[300010];
int main()
{
    int n;
    long long s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1, greater<int>());
    int len = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ++len;
        if (1LL * len * a[i] >= s)
            ++ans, len = 0;
    }
    cout << ans;
}
