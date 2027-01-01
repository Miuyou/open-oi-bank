#include <bits/stdc++.h>
using namespace std;
int a[500010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    int j = n;
    while (j > 1 && a[j - 1] <= a[j])
        --j;
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        if (i >= 2 && a[i - 1] > a[i])
            break;
        j = max(j, i + 2);
        while (i && j <= n && a[i] > a[j])
            ++j;
        ans += n - j + 2;
    }
    cout << ans;
}
