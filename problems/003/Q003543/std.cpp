#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], B;
vector<long long> s[500];
void change(int p, int v)
{
    for (int d = 1; d <= B; ++d)
        s[d][p % d] += v - a[p];
    a[p] = v;
}
int main()
{
    int n, q;
    cin >> n >> q;
    B = sqrt(n);
    for (int d = 1; d <= B; ++d)
        s[d].resize(d);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        change(i, x);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
            change(x, y);
        else
        {
            long long ans = 0;
            if (x <= B)
                ans = s[x][y];
            else
            {
                for (int i = y ? y : x; i <= n; i += x)
                    ans += a[i];
            }
            printf("%lld\n", ans);
        }
    }
}
