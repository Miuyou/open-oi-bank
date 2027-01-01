#include <bits/stdc++.h>
using namespace std;
int a[200010], b[200010];
int main()
{
    int n, m, w;
    cin >> n >> m >> w;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; ++i)
        scanf("%d", &b[i]);
    sort(a + 1, a + n + 1);
    sort(b + 1, b + m + 1);
    int j = 1;
    for (int i = n; i >= 1 && j <= m; --i)
        if (a[i] + b[j] <= w)
            j++;
    cout << n + m - (j - 1);
}
