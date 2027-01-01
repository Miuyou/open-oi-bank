#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long a[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y, c;
        scanf("%d%d%d", &x, &y, &c);
        if (x < y)
        {
            a[x] += c;
            a[y] -= c;
        }
    }
    for (int i = 1; i < n; ++i)
    {
        a[i] += a[i - 1];
        printf("%lld%c", a[i], i + 1 == n ? '\n' : ' ');
    }
}
