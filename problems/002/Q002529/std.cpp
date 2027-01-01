#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    if (a + b - 1 > n || 1LL * a * b < n)
    {
        cout << -1;
        return 0;
    }
    int p = 0, cnt = 0;
    for (int i = 1; i <= a; ++i)
    {
        int len = min(b, n - p - (a - i));
        for (int j = p + len; j > p; --j)
            printf("%d%c", j, ++cnt == n ? '\n' : ' ');
        p += len;
    }
}
