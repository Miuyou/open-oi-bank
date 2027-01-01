#include <bits/stdc++.h>
using namespace std;
char d[500010];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    if (abs(a - b) > 1 || a + b > n - 2)
    {
        cout << -1;
        return 0;
    }
    d[1] = a >= b ? '<' : '>';
    for (int i = 2; i < n; ++i)
    {
        d[i] = d[i - 1];
        if (i <= a + b + 1)
            d[i] = d[i - 1] == '<' ? '>' : '<';
    }
    int cnt = 0;
    for (int l = 1; l <= n;)
    {
        int r = l;
        while (r < n && d[r] == '>')
            r++;
        for (int j = r; j >= l; --j)
            printf("%d%c", j, ++cnt == n ? '\n' : ' ');
        l = r + 1;
    }
}
