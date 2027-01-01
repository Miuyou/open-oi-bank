#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const long long inf = 1000000000000000000LL;
long long f[N];
int c[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int j = 1; j <= m; ++j)
        cin >> c[j];
    for (int j = 1; j <= m; ++j)
        cin >> f[j];
    for (int i = 2; i <= n; ++i)
    {
        long long x = -inf, y = -inf;
        int id = 0;
        for (int j = 1; j <= m; ++j)
        {
            if (f[j] > x)
            {
                y = x;
                x = f[j];
                id = j;
            }
            else
                y = max(y, f[j]);
        }
        for (int j = 1; j <= m; ++j)
        {
            int a;
            scanf("%d", &a);
            f[j] = max(f[j] - c[j], j == id ? y : x) + a;
        }
    }
    cout << *max_element(f + 1, f + m + 1);
}
