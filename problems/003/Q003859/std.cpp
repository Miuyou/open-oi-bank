#include <bits/stdc++.h>
using namespace std;
long long a[300005];
int main()
{
    int n;
    long long s = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long w, p;
        scanf("%lld%lld", &w, &p);
        a[i] = w * p;
        s += a[i];
    }
    if (!s)
    {
        puts("NA");
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        printf("%.12f%c", (double)a[i] / s, i == n ? '\n' : ' ');
}
