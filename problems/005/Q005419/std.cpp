#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, a[N], p[N];
long long ans[N];
bool cmp(int x, int y)
{
    if (a[x] != a[y])
        return a[x] < a[y];
    return x < y;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    sort(p + 1, p + n + 1, cmp);
    long long t = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = p[i];
        t <<= a[x] - a[p[i - 1]];
        if (t >= (1LL << a[x]))
        {
            puts("-1");
            return 0;
        }
        ans[x] = t++;
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = a[i] - 1; j >= 0; --j)
            cout << (ans[i] >> j & 1);
        cout << "\n";
    }
}
