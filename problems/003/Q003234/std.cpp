#include <bits/stdc++.h>
using namespace std;
int a[300005];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    sort(a + 1, a + n + 1);
    long long ans = 0;
    for (int i = 1, j = 1; i <= n; ++i)
    {
        if (a[i] != a[j])
            j = i;
        ans += j - 1;
    }
    cout << ans;
}
