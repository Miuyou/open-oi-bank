#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
long long w[N];
int a[N], cnt[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &w[i]);
    for (int i = 1; i <= n - 2; ++i)
    {
        scanf("%d", &a[i]);
        ++cnt[a[i]];
    }
    int p = 1;
    while (cnt[p])
        ++p;
    int x = p;
    for (int i = 1; i <= n - 2; ++i)
    {
        int y = a[i];
        printf("%lld%c", w[x], i == n - 2 ? '\n' : ' ');
        w[y] += w[x];
        if (!--cnt[y] && y < p)
            x = y;
        else
        {
            ++p;
            while (cnt[p])
                ++p;
            x = p;
        }
    }
}
