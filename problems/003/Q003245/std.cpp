#include <bits/stdc++.h>
using namespace std;
int a[2005][2005], x[2005];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = i; j <= n; ++j)
            scanf("%d", &a[i][j]);
    for (int i = n; i >= 1; --i)
    {
        long long s = a[i][i];
        for (int j = i + 1; j <= n; ++j)
            s = (s - 1LL * a[i][j] * x[j]) % m;
        x[i] = (s + m) % m;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", x[i], i == n ? '\n' : ' ');
}
